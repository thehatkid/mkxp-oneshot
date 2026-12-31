#ifndef GNOME_FUN_H
#define GNOME_FUN_H

#ifdef __cplusplus
#include <cstddef>
#include <cstdint>
#else
#include <stddef.h>
#include <stdint.h>
#endif

/* Copy-paste of necessary prototypes and definitions from GNOME include files.
   Therefore, GNOME includes are not needed to compile this code. */

#ifndef __G_TYPES_H__
typedef char gchar;
typedef int gint;
typedef short gshort;
typedef long glong;
typedef unsigned char guchar;
typedef unsigned int guint;
typedef unsigned short gushort;
typedef unsigned long gulong;
typedef float gfloat;
typedef double gdouble;
typedef int32_t gint32;
typedef uint32_t guint32;
typedef int64_t gint64;
typedef uint64_t guint64;
typedef size_t gsize;
typedef gint gboolean;
typedef void *gpointer;
typedef const void *gconstpointer;
#endif // __G_TYPES_H__

#ifndef __G_TYPE_H__
typedef gsize GType;

typedef struct _GValue GValue;
typedef struct _GTypeClass GTypeClass;
typedef struct _GTypeInstance GTypeInstance;

#define G_TYPE_FUNDAMENTAL_SHIFT (2)

#define	G_TYPE_MAKE_FUNDAMENTAL(x) ((GType)((x) << G_TYPE_FUNDAMENTAL_SHIFT))

#define G_TYPE_INVALID G_TYPE_MAKE_FUNDAMENTAL(0)
#define G_TYPE_DOUBLE G_TYPE_MAKE_FUNDAMENTAL(15)
#endif // __G_TYPE_H__

#ifndef __G_VALUE_H__
struct _GValue
{
	GType g_type;
	union
	{
		gint v_int;
		guint v_uint;
		glong v_long;
		gulong v_ulong;
		gint64 v_int64;
		guint64 v_uint64;
		gfloat v_float;
		gdouble v_double;
		gpointer v_pointer;
	} data[2];
};

#define G_VALUE_INIT { 0, { { 0 } } }
#endif // __G_VALUE_H__

#ifndef __G_VARIANT_H__
typedef struct _GVariant GVariant;
#endif // __G_VARIANT_H__

#ifndef __G_VARIANT_TYPE_H__
typedef struct _GVariantType GVariantType;
#endif // __G_VARIANT_TYPE_H__

#ifndef __G_MAIN_H__
typedef gboolean (*GSourceFunc)(gpointer user_data);
#endif // __G_MAIN_H__

#ifndef __G_QUARK_H__
typedef guint32 GQuark;
#endif // __G_QUARK_H__

#ifndef __G_ERROR_H__
typedef struct _GError GError;

struct _GError
{
	GQuark domain;
	gint code;
	gchar *message;
};
#endif // __G_ERROR_H__

#ifndef __G_CLOSURE_H__
typedef struct _GClosure GClosure;

typedef void (*GCallback)(void);
typedef void (*GClosureNotify)(gpointer data, GClosure *closure);

#define	G_CALLBACK(f) ((GCallback)(f))
#endif // __G_CLOSURE_H__

#ifndef __G_SIGNAL_H__
typedef enum
{
	G_CONNECT_DEFAULT = 0,
	G_CONNECT_AFTER   = 1 << 0,
	G_CONNECT_SWAPPED = 1 << 1
} GConnectFlags;

#define g_signal_connect(instance, detailed_signal, c_handler, data) \
	dynGObject.g_signal_connect_data((instance), (detailed_signal), (c_handler), (data), NULL, (GConnectFlags)0)
#endif // __G_SIGNAL_H__

#ifndef __GIO_TYPES_H__
typedef struct _GSettings GSettings;
typedef struct _GSettingsBackend GSettingsBackend;
typedef struct _GCancellable GCancellable;
typedef struct _GDBusConnection GDBusConnection;
#endif // __GIO_TYPES_H__

#ifndef __G_SETTINGS_SCHEMA_H__
typedef struct _GSettingsSchema GSettingsSchema;
typedef struct _GSettingsSchemaSource GSettingsSchemaSource;
typedef struct _GSettingsSchemaKey GSettingsSchemaKey;
#endif // __G_SETTINGS_SCHEMA_H__

#ifndef __GIO_ENUMS_H__
typedef enum
{
	G_BUS_TYPE_STARTER = -1,
	G_BUS_TYPE_NONE    = 0,
	G_BUS_TYPE_SYSTEM  = 1,
	G_BUS_TYPE_SESSION = 2
} GBusType;

typedef enum {
	G_DBUS_CALL_FLAGS_NONE                            = 0,
	G_DBUS_CALL_FLAGS_NO_AUTO_START                   = 1 << 0,
	G_DBUS_CALL_FLAGS_ALLOW_INTERACTIVE_AUTHORIZATION = 1 << 1
} GDBusCallFlags;
#endif // __GIO_ENUMS_H__

#ifndef __GTK_H__
typedef enum
{
	GTK_MESSAGE_INFO,
	GTK_MESSAGE_WARNING,
	GTK_MESSAGE_QUESTION,
	GTK_MESSAGE_ERROR,
	GTK_MESSAGE_OTHER
} GtkMessageType;

typedef enum
{
	GTK_BUTTONS_NONE,
	GTK_BUTTONS_OK,
	GTK_BUTTONS_CLOSE,
	GTK_BUTTONS_CANCEL,
	GTK_BUTTONS_YES_NO,
	GTK_BUTTONS_OK_CANCEL
} GtkButtonsType;

typedef enum
{
	GTK_RESPONSE_NONE         = -1,
	GTK_RESPONSE_REJECT       = -2,
	GTK_RESPONSE_ACCEPT       = -3,
	GTK_RESPONSE_DELETE_EVENT = -4,
	GTK_RESPONSE_OK           = -5,
	GTK_RESPONSE_CANCEL       = -6,
	GTK_RESPONSE_CLOSE        = -7,
	GTK_RESPONSE_YES          = -8,
	GTK_RESPONSE_NO           = -9,
	GTK_RESPONSE_APPLY        = -10,
	GTK_RESPONSE_HELP         = -11
} GtkResponseType;

typedef enum
{
	GTK_DIALOG_MODAL               = 1 << 0,
	GTK_DIALOG_DESTROY_WITH_PARENT = 1 << 1,
	GTK_DIALOG_USE_HEADER_BAR      = 1 << 2
} GtkDialogFlags;

typedef struct _GtkWidget GtkWidget;
typedef struct _GtkButton GtkButton;
typedef struct _GtkWindow GtkWindow;
typedef struct _GtkDialog GtkDialog;
#endif // __GTK_H__

#ifndef __GDK_H__
typedef struct _GdkDisplay GdkDisplay;
typedef struct _GdkMonitor GdkMonitor;
typedef struct _GdkWindow GdkWindow;
typedef struct _GdkEvent GdkEvent;
#endif // __GDK_H__

#ifndef X_H
/* Forward declare Xlib types */
typedef unsigned long XID;
typedef XID Window;
#endif // X_H

/* Implementation bits */
#if defined(G_DISABLE_CAST_CHECKS) || defined(__OPTIMIZE__)
#define _DYN_G_TYPE_CIC(ip, gt, ct) ((ct *)(void *)ip)
#define _DYN_G_TYPE_CCC(cp, gt, ct) ((ct *)(void *)cp)
#else
#define _DYN_G_TYPE_CIC(ip, gt, ct) ((ct *)(void *)dynGObject.g_type_check_instance_cast((GTypeInstance *)ip, gt))
#define _DYN_G_TYPE_CCC(cp, gt, ct) ((ct *)(void *)dynGObject.g_type_check_class_cast((GTypeClass *)cp, gt))
#endif
#define _DYN_G_TYPE_CIT(ip, gt) (dynGObject.g_type_check_instance_is_a((GTypeInstance *) ip, gt))

#define DYN_G_TYPE_CHECK_INSTANCE_CAST(instance, g_type, c_type) (_DYN_G_TYPE_CIC((instance), (g_type), c_type))
#define DYN_G_TYPE_CHECK_CLASS_CAST(g_class, g_type, c_type) (_DYN_G_TYPE_CCC((g_class), (g_type), c_type))
#define DYN_G_TYPE_CHECK_INSTANCE_TYPE(instance, g_type) (_DYN_G_TYPE_CIT((instance), (g_type)))

#define DYN_GTK_TYPE_WIDGET (dynGtk.gtk_widget_get_type())
#define DYN_GTK_TYPE_BUTTON (dynGtk.gtk_button_get_type())
#define DYN_GTK_TYPE_WINDOW (dynGtk.gtk_window_get_type())
#define DYN_GTK_TYPE_DIALOG (dynGtk.gtk_dialog_get_type())

#define DYN_GTK_WIDGET(widget) (DYN_G_TYPE_CHECK_INSTANCE_CAST((widget), DYN_GTK_TYPE_WIDGET, GtkWidget))
#define DYN_GTK_BUTTON(obj) (DYN_G_TYPE_CHECK_INSTANCE_CAST((obj), DYN_GTK_TYPE_BUTTON, GtkButton))
#define DYN_GTK_WINDOW(obj) (DYN_G_TYPE_CHECK_INSTANCE_CAST((obj), DYN_GTK_TYPE_WINDOW, GtkWindow))
#define DYN_GTK_DIALOG(obj) (DYN_G_TYPE_CHECK_INSTANCE_CAST((obj), DYN_GTK_TYPE_DIALOG, GtkDialog))

#define DYN_GDK_TYPE_X11_DISPLAY (dynGdk.gdk_x11_display_get_type())
#define DYN_GDK_TYPE_X11_WINDOW (dynGdk.gdk_x11_window_get_type())

#define DYN_GDK_IS_X11_DISPLAY(object) (DYN_G_TYPE_CHECK_INSTANCE_TYPE((object), DYN_GDK_TYPE_X11_DISPLAY))
#define DYN_GDK_IS_X11_WINDOW(object) (DYN_G_TYPE_CHECK_INSTANCE_TYPE((object), DYN_GDK_TYPE_X11_WINDOW))

/* Macro aliases */
#ifndef __GTK_H__
#define GTK_WIDGET DYN_GTK_WIDGET
#define GTK_BUTTON DYN_GTK_BUTTON
#define GTK_WINDOW DYN_GTK_WINDOW
#define GTK_DIALOG DYN_GTK_DIALOG
#endif // __GTK_H__

#ifndef __GDK_X11_DISPLAY_H__
#define GDK_IS_X11_DISPLAY DYN_GDK_IS_X11_DISPLAY
#endif // __GDK_X11_DISPLAY_H__

#ifndef __GDK_X11_WINDOW_H__
#define GDK_IS_X11_WINDOW DYN_GDK_IS_X11_WINDOW
#endif // __GDK_X11_WINDOW_H__

/* Glib prototypes */
typedef void (*GERRORFREEPROC)(GError *error);
typedef guint (*GIDLEADDPROC)(GSourceFunc function, gpointer data);
typedef GVariant *(*GVARIANTNEWPROC)(const gchar *format_string, ...);
typedef void (*GVARIANTUNREFPROC)(GVariant *value);

/* GObject prototypes */
typedef void (*GOBJECTUNREFPROC)(gpointer object);
typedef GTypeInstance *(*GTYPECHECKINSTANCECASTPROC)(GTypeInstance *instance, GType iface_typ);
typedef GTypeClass *(*GTYPECHECKCLASSCAST)(GTypeClass *g_class, GType is_a_type);
typedef gboolean (*GTYPECHECKINSTANCEISAPROC)(GTypeInstance *instance, GType iface_type);
typedef gulong (*GSIGNALCONNECTDATAPROC)(gpointer instance, const gchar *detailed_signal, GCallback c_handler, gpointer data, GClosureNotify destroy_data, GConnectFlags connect_flags);

/* Gio prototypes */
typedef GSettings *(*GSETTINGSNEWPROC)(const gchar *schema_id);
typedef GSettings *(*GSETTINGSNEWFULLPROC)(GSettingsSchema *schema, GSettingsBackend *backend, const gchar *path);
typedef void (*GSETTINGSSYNCPROC)(void);
typedef void (*GSETTINGSSCHEMAUNREFPROC)(GSettingsSchema *schema);
typedef void (*GSETTINGSSCHEMASOURCEUNREFPROC)(GSettingsSchemaSource *source);
typedef GSettingsSchemaSource *(*GSETTINGSSCHEMASOURCEGETDEFAULTPROC)(void);
typedef GSettingsSchemaSource *(*GSETTINGSSCHEMASOURCENEWFROMDIRECTORYPROC)(const gchar *directory, GSettingsSchemaSource *parent, gboolean trusted, GError **error);
typedef GSettingsSchema *(*GSETTINGSSCHEMASOURCELOOKUPPROC)(GSettingsSchemaSource *source, const gchar *schema_id, gboolean recursive);
typedef gchar *(*GSETTINGSGETSTRINGPROC)(GSettings *settings, const gchar *key);
typedef gboolean (*GSETTINGSSETSTRINGPROC)(GSettings *settings, const gchar *key, const gchar *value);
typedef GDBusConnection *(*GBUSGETSYNCPROC)(GBusType bus_type, GCancellable *cancellable, GError **error);
typedef GVariant *(*GDBUSCONNECTIONCALLSYNCPROC)(GDBusConnection *connection, const gchar *bus_name, const gchar *object_pat, const gchar *interface_name, const gchar *method_name, GVariant *parameters, const GVariantType *reply_type, GDBusCallFlags flags, gint timeout_msec, GCancellable *cancellable, GError **error);

/* Gtk prototypes */
typedef void (*GTKINITPROC)(int *argc, char ***argv);
typedef gboolean (*GTKINITCHECKPROC)(int *argc, char ***argv);
typedef void (*GTKMAINPROC)(void);
typedef void (*GTKMAINQUITPROC)(void);
typedef gboolean (*GTKMAINITERATIONDOPROC)(gboolean blocking);
typedef gboolean (*GTKEVENTSPENDINGPROC)(void);
typedef GType (*GTKWIDGETGETTYPEPROC)(void);
typedef GdkDisplay *(*GTKWIDGETGETDISPLAYPROC)(GtkWidget *widget);
typedef GdkWindow *(*GTKWIDGETGETWINDOWPROC)(GtkWidget *widget);
typedef void (*GTKWIDGETREALIZEPROC)(GtkWidget *widget);
typedef void (*GTKWIDGETDESTROYPROC)(GtkWidget *widget);
typedef void (*GTKWIDGETSHOWALLPROC)(GtkWidget *widget);
typedef GType (*GTKBUTTONGETTYPEPROC)(void);
typedef void (*GTKBUTTONSETLABELPROC)(GtkButton *button, const gchar *label);
typedef GType (*GTKWINDOWGETTYPEPROC)(void);
typedef void (*GTKWINDOWSETTITLEPROC)(GtkWindow *window, const gchar *title);
typedef void (*GTKWINDOWPRESENTWITHTIMEPROC)(GtkWindow *window, guint32 timestamp);
typedef GType (*GTKDIALOGGETTYPEPROC)(void);
typedef gint (*GTKDIALOGRUNPROC)(GtkDialog *dialog);
typedef void (*GTKDIALOGSETDEFAULTRESPONSEPROC)(GtkDialog *dialog, gint response_id);
typedef GtkWidget *(*GTKDIALOGGETWIDGETFORRESPONSEPROC)(GtkDialog *dialog, gint response_id);
typedef GtkWidget *(*GTKMESSAGEDIALOGNEWPROC)(GtkWindow *parent, GtkDialogFlags flags, GtkMessageType type, GtkButtonsType buttons, const gchar *message_format, ...);

/* Gdk prototypes */
typedef void (*GDKSETALLOWEDBACKENDSPROC)(const gchar *backends);
typedef GdkDisplay *(*GDKDISPLAYOPENPROC)(const gchar *display_name);
typedef GdkDisplay *(*GDKDISPLAYGETDEFAULTPROC)(void);
typedef int (*GDKDISPLAYGETNMONITORSPROC)(GdkDisplay *display);
typedef GdkMonitor *(*GDKDISPLAYGETMONITORPROC)(GdkDisplay *display, int monitor_num);
typedef GdkMonitor *(*GDKDISPLAYGETPRIMARYMONITORPROC)(GdkDisplay *display);
typedef const char *(*GDKMONITORGETMODELPROC)(GdkMonitor *monitor);
typedef void (*GDKWINDOWSETTRANSIENTFORPROC)(GdkWindow *window, GdkWindow *parent);
typedef GType (*GDKX11DISPLAYGETTYPEPROC)(void);
typedef GType (*GDKX11WINDOWGETTYPEPROC)(void);
typedef guint32 (*GDKX11GETSERVERTIMEPROC)(GdkWindow *window);
typedef GdkWindow *(*GDKX11WINDOWFOREIGNNEWFORDISPLAYPROC)(GdkDisplay *display, Window window);

#define GNOME_FUNC(name, type) type name;

#define DYN_GLIB_FUNCS \
	GNOME_FUNC(g_error_free, GERRORFREEPROC) \
	GNOME_FUNC(g_idle_add, GIDLEADDPROC) \
	GNOME_FUNC(g_variant_new, GVARIANTNEWPROC) \
	GNOME_FUNC(g_variant_unref, GVARIANTUNREFPROC)

#define DYN_GOBJECT_FUNCS \
	GNOME_FUNC(g_object_unref, GOBJECTUNREFPROC) \
	GNOME_FUNC(g_type_check_instance_cast, GTYPECHECKINSTANCECASTPROC) \
	GNOME_FUNC(g_type_check_class_cast, GTYPECHECKCLASSCAST) \
	GNOME_FUNC(g_type_check_instance_is_a, GTYPECHECKINSTANCEISAPROC) \
	GNOME_FUNC(g_signal_connect_data, GSIGNALCONNECTDATAPROC)

#define DYN_GIO_FUNCS \
	GNOME_FUNC(g_settings_new, GSETTINGSNEWPROC) \
	GNOME_FUNC(g_settings_new_full, GSETTINGSNEWFULLPROC) \
	GNOME_FUNC(g_settings_sync, GSETTINGSSYNCPROC) \
	GNOME_FUNC(g_settings_schema_unref, GSETTINGSSCHEMAUNREFPROC) \
	GNOME_FUNC(g_settings_schema_source_unref, GSETTINGSSCHEMASOURCEUNREFPROC) \
	GNOME_FUNC(g_settings_schema_source_get_default, GSETTINGSSCHEMASOURCEGETDEFAULTPROC) \
	GNOME_FUNC(g_settings_schema_source_new_from_directory, GSETTINGSSCHEMASOURCENEWFROMDIRECTORYPROC) \
	GNOME_FUNC(g_settings_schema_source_lookup, GSETTINGSSCHEMASOURCELOOKUPPROC) \
	GNOME_FUNC(g_settings_get_string, GSETTINGSGETSTRINGPROC) \
	GNOME_FUNC(g_settings_set_string, GSETTINGSSETSTRINGPROC) \
	GNOME_FUNC(g_bus_get_sync, GBUSGETSYNCPROC) \
	GNOME_FUNC(g_dbus_connection_call_sync, GDBUSCONNECTIONCALLSYNCPROC)

#define DYN_GTK_FUNCS \
	GNOME_FUNC(gtk_init, GTKINITPROC) \
	GNOME_FUNC(gtk_init_check, GTKINITCHECKPROC) \
	GNOME_FUNC(gtk_main, GTKMAINPROC) \
	GNOME_FUNC(gtk_main_quit, GTKMAINQUITPROC) \
	GNOME_FUNC(gtk_main_iteration_do, GTKMAINITERATIONDOPROC) \
	GNOME_FUNC(gtk_events_pending, GTKEVENTSPENDINGPROC) \
	GNOME_FUNC(gtk_widget_get_type, GTKWIDGETGETTYPEPROC) \
	GNOME_FUNC(gtk_widget_get_display, GTKWIDGETGETDISPLAYPROC) \
	GNOME_FUNC(gtk_widget_get_window, GTKWIDGETGETWINDOWPROC) \
	GNOME_FUNC(gtk_widget_realize, GTKWIDGETREALIZEPROC) \
	GNOME_FUNC(gtk_widget_destroy, GTKWIDGETDESTROYPROC) \
	GNOME_FUNC(gtk_widget_show_all, GTKWIDGETSHOWALLPROC) \
	GNOME_FUNC(gtk_button_get_type, GTKBUTTONGETTYPEPROC) \
	GNOME_FUNC(gtk_button_set_label, GTKBUTTONSETLABELPROC) \
	GNOME_FUNC(gtk_window_get_type, GTKWINDOWGETTYPEPROC) \
	GNOME_FUNC(gtk_window_set_title, GTKWINDOWSETTITLEPROC) \
	GNOME_FUNC(gtk_window_present_with_time, GTKWINDOWPRESENTWITHTIMEPROC) \
	GNOME_FUNC(gtk_dialog_get_type, GTKDIALOGGETTYPEPROC) \
	GNOME_FUNC(gtk_dialog_run, GTKDIALOGRUNPROC) \
	GNOME_FUNC(gtk_dialog_set_default_response, GTKDIALOGSETDEFAULTRESPONSEPROC) \
	GNOME_FUNC(gtk_dialog_get_widget_for_response, GTKDIALOGGETWIDGETFORRESPONSEPROC) \
	GNOME_FUNC(gtk_message_dialog_new, GTKMESSAGEDIALOGNEWPROC)

#define DYN_GDK_FUNCS \
	GNOME_FUNC(gdk_set_allowed_backends, GDKSETALLOWEDBACKENDSPROC) \
	GNOME_FUNC(gdk_display_open, GDKDISPLAYOPENPROC) \
	GNOME_FUNC(gdk_display_get_default, GDKDISPLAYGETDEFAULTPROC) \
	GNOME_FUNC(gdk_display_get_n_monitors, GDKDISPLAYGETNMONITORSPROC) \
	GNOME_FUNC(gdk_display_get_monitor, GDKDISPLAYGETMONITORPROC) \
	GNOME_FUNC(gdk_display_get_primary_monitor, GDKDISPLAYGETPRIMARYMONITORPROC) \
	GNOME_FUNC(gdk_monitor_get_model, GDKMONITORGETMODELPROC) \
	GNOME_FUNC(gdk_window_set_transient_for, GDKWINDOWSETTRANSIENTFORPROC) \
	GNOME_FUNC(gdk_x11_display_get_type, GDKX11DISPLAYGETTYPEPROC) \
	GNOME_FUNC(gdk_x11_window_get_type, GDKX11WINDOWGETTYPEPROC) \
	GNOME_FUNC(gdk_x11_get_server_time, GDKX11GETSERVERTIMEPROC) \
	GNOME_FUNC(gdk_x11_window_foreign_new_for_display, GDKX11WINDOWFOREIGNNEWFORDISPLAYPROC)

struct GlibFunctions
{
	DYN_GLIB_FUNCS
};

struct GObjectFunctions
{
	DYN_GOBJECT_FUNCS
};

struct GioFunctions
{
	DYN_GIO_FUNCS
};

struct GtkFunctions
{
	DYN_GTK_FUNCS
};

struct GdkFunctions
{
	DYN_GDK_FUNCS
};

#undef GNOME_FUNC

extern struct GlibFunctions dynGlib;
extern struct GObjectFunctions dynGObject;
extern struct GioFunctions dynGio;
extern struct GtkFunctions dynGtk;
extern struct GdkFunctions dynGdk;

extern bool dynGtkIsInit;

void initGlibFunctions();
void initGObjectFunctions();
void initGioFunctions();
void initGtkFunctions();
void initGdkFunctions();

void initGnomeFunctions();

#endif // GNOME_FUN_H
