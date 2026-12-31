#include "messagebox.h"
#include "debugwriter.h"
#include "oneshot.h"

#include <atomic>

#include <SDL2/SDL_error.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_thread.h>
#include <SDL2/SDL_messagebox.h>

#ifdef __linux__
#include <SDL2/SDL_syswm.h>
#include "gnome-fun.h"
#elif defined(__APPLE__)
#include <pthread.h>
#include <dispatch/dispatch.h>
#endif

struct SdlDialogState
{
	std::atomic<bool> responded;
	int buttonid;
	const SDL_MessageBoxData &box;
};

static int dialog_sdl_proc(void *data)
{
	SdlDialogState *state = static_cast<SdlDialogState *>(data);
	int status = SDL_ShowMessageBox(&state->box, &state->buttonid);
	if (status < 0)
		Debug() << "dialog_sdl: Unable to show message box:" << SDL_GetError();
	state->responded = true;
	return status;
}

static int dialog_sdl(SDL_Window *window, const DialogBoxData &data)
{
	SDL_MessageBoxData box {};
	box.title = data.title;
	box.message = data.body;
	box.colorScheme = nullptr;

#ifdef __linux__
	// Thread unsafe, we don't attach the parent here
	box.window = nullptr;
#else
	box.window = window;
#endif

	switch (data.type)
	{
		case Oneshot::MSG_INFO:
		case Oneshot::MSG_YESNO:
		default:
			box.flags = SDL_MESSAGEBOX_INFORMATION;
			break;
		case Oneshot::MSG_WARN:
			box.flags = SDL_MESSAGEBOX_WARNING;
			break;
		case Oneshot::MSG_ERR:
			box.flags = SDL_MESSAGEBOX_ERROR;
			break;
	}

	SDL_MessageBoxButtonData buttons[2] {};
	if (data.type == Oneshot::MSG_YESNO) {
		box.numbuttons = 2;

		buttons[0].flags = SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT;
		buttons[0].buttonid = 1;
		buttons[0].text = data.buttonYes;

		buttons[1].flags = SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT;
		buttons[1].buttonid = 0;
		buttons[1].text = data.buttonNo;
	} else {
		box.numbuttons = 1;

		buttons[0].flags = (
			SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT |
			SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT
		);
		buttons[0].buttonid = 1;
		buttons[0].text = "OK";
	}
	box.buttons = buttons;

	SdlDialogState state { { false }, -1, box };
#ifdef __linux__
	SDL_Thread *thread = SDL_CreateThread(dialog_sdl_proc, "sdl_msgbox", &state);
	if (thread) {
		while (!state.responded.load())
		{
			// Respond to window events (pings) so we are still running
			SDL_PumpEvents();
			SDL_Delay(5);
		}
		SDL_WaitThread(thread, nullptr);
	} else {
		// Fallback, blocking EventThread until the box is closed
		dialog_sdl_proc(&state);
	}
#elif defined(__APPLE__)
	if (pthread_main_np()) {
		dialog_sdl_proc(&state);
	} else {
		dispatch_sync(dispatch_get_main_queue(), ^{
			dialog_sdl_proc(&state);
		});
	}
#else
	dialog_sdl_proc(&state);
#endif

	return state.buttonid;
}

#ifdef __linux__
struct GtkDialogState
{
	bool responded;
	bool destroyed;
	int response;
};

static gboolean on_gtk_dialog_map(GtkWidget *widget, GdkEvent *event, gpointer data)
{
	GdkWindow *window = dynGtk.gtk_widget_get_window(widget);
	// Make the window focused
	if (window && GDK_IS_X11_WINDOW(window)) {
		guint32 timestamp = dynGdk.gdk_x11_get_server_time(window);
		dynGtk.gtk_window_present_with_time(GTK_WINDOW(widget), timestamp);
	}
	// Do not call window present here on Wayland as it will deadlock
	return 0; // gboolean FALSE
}

static void on_gtk_dialog_response(GtkDialog *dialog, gint response_id, gpointer data)
{
	GtkDialogState *state = static_cast<GtkDialogState *>(data);
	state->responded = true;
	state->response = response_id;
}

static void on_gtk_dialog_destroy(GtkWidget *widget, gpointer data)
{
	GtkDialogState *state = static_cast<GtkDialogState *>(data);
	state->responded = true;
	state->destroyed = true;
}

static int dialog_gtk(SDL_Window *window, const DialogBoxData &data)
{
	Window x11_window = 0;
	SDL_SysWMinfo wmInfo;
	SDL_VERSION(&wmInfo.version);
	if (SDL_GetWindowWMInfo(window, &wmInfo)) {
		if (wmInfo.subsystem == SDL_SYSWM_X11)
			x11_window = wmInfo.info.x11.window;
	} else
		Debug() << "dialog_gtk: No window manager info:" << SDL_GetError();

	GtkMessageType type;
	GtkButtonsType buttons = GTK_BUTTONS_OK;
	switch (data.type)
	{
		case Oneshot::MSG_INFO:
		default:
			type = GTK_MESSAGE_INFO;
			break;
		case Oneshot::MSG_YESNO:
			type = GTK_MESSAGE_QUESTION;
			buttons = GTK_BUTTONS_YES_NO;
			break;
		case Oneshot::MSG_WARN:
			type = GTK_MESSAGE_WARNING;
			break;
		case Oneshot::MSG_ERR:
			type = GTK_MESSAGE_ERROR;
			break;
	}

	GtkDialogState state { false, false, GTK_RESPONSE_NONE };

	GtkWidget *dialog = dynGtk.gtk_message_dialog_new(
		nullptr, GTK_DIALOG_MODAL, type, buttons,
		"%s", data.body
	);
	dynGtk.gtk_window_set_title(GTK_WINDOW(dialog), data.title);

	if (buttons == GTK_BUTTONS_YES_NO) {
		dynGtk.gtk_dialog_set_default_response(GTK_DIALOG(dialog), GTK_RESPONSE_YES);
		GtkWidget *btnYes = dynGtk.gtk_dialog_get_widget_for_response(
			GTK_DIALOG(dialog), GTK_RESPONSE_YES
		);
		GtkWidget *btnNo = dynGtk.gtk_dialog_get_widget_for_response(
			GTK_DIALOG(dialog), GTK_RESPONSE_NO
		);
		if (btnYes)
			dynGtk.gtk_button_set_label(GTK_BUTTON(btnYes), data.buttonYes);
		if (btnNo)
			dynGtk.gtk_button_set_label(GTK_BUTTON(btnNo), data.buttonNo);
	}

	g_signal_connect(dialog, "map-event", G_CALLBACK(on_gtk_dialog_map), nullptr);
	g_signal_connect(dialog, "response", G_CALLBACK(on_gtk_dialog_response), &state);
	g_signal_connect(dialog, "destroy", G_CALLBACK(on_gtk_dialog_destroy), &state);

	dynGtk.gtk_widget_realize(dialog);

	// Set the game window transient for dialog
	GdkWindow *gdkParent = nullptr;
	if (wmInfo.subsystem == SDL_SYSWM_X11 && x11_window != 0) {
		GdkDisplay *gdkDisplay = dynGtk.gtk_widget_get_display(dialog);
		if (GDK_IS_X11_DISPLAY(gdkDisplay)) {
			gdkParent = dynGdk.gdk_x11_window_foreign_new_for_display(gdkDisplay, x11_window);
			GdkWindow *gdkDialog = dynGtk.gtk_widget_get_window(dialog);
			if (gdkParent && gdkDialog)
				dynGdk.gdk_window_set_transient_for(gdkDialog, gdkParent);
		}
	}

	dynGtk.gtk_widget_show_all(dialog);
	while (!state.responded)
	{
		while (dynGtk.gtk_events_pending())
			dynGtk.gtk_main_iteration_do(0);

		// Respond to window events (pings) so we are still running
		SDL_PumpEvents();
		SDL_Delay(5);
	}

	if (!state.destroyed) {
		dynGtk.gtk_widget_destroy(dialog);

		// Iterate last Gtk events to unmap the dialog
		while (dynGtk.gtk_events_pending())
			dynGtk.gtk_main_iteration_do(0);
	}

	if (gdkParent)
		dynGObject.g_object_unref(gdkParent);

	return state.response;
}
#endif // __linux__

namespace MKXPMessageBox
{
	int dialog(SDL_Window *window, const DialogBoxData &data)
	{
#ifdef __linux__
		if (dynGtkIsInit)
			return dialog_gtk(window, data);
		else
			return dialog_sdl(window, data);
#else
		return dialog_sdl(window, data);
#endif
	}
}
