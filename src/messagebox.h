#ifndef MESSAGEBOX_H
#define MESSAGEBOX_H

struct SDL_Window;

struct DialogBoxData
{
	int type;

	const char *body;
	const char *title;

	const char *buttonYes;
	const char *buttonNo;
};

namespace MKXPMessageBox
{
	int dialog(SDL_Window *window, const DialogBoxData &data);
}

#endif // MESSAGEBOX_H
