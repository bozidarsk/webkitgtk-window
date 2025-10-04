#include <stdio.h>
#include <gtk/gtk.h>
#include <webkit/webkit.h>

struct AppData 
{
	const char *url, *title;
	int width, height;
};

void keypress(GtkWidget* webview, guint key, guint keycode, GdkModifierType state, GtkEventControllerKey* eventController) 
{
	if (key == GDK_KEY_F5 || ((key == GDK_KEY_r || key == GDK_KEY_R) && (state & GDK_CONTROL_MASK) != 0)) 
	{
		if ((state & GDK_SHIFT_MASK) != 0)
			webkit_web_view_reload_bypass_cache(WEBKIT_WEB_VIEW(webview));
		else
			webkit_web_view_reload(WEBKIT_WEB_VIEW(webview));
	}
}

void activate(GtkApplication* app, const struct AppData* appData) 
{
	GtkWindow* window = GTK_WINDOW(gtk_application_window_new(app));
	WebKitWebView* webview = WEBKIT_WEB_VIEW(webkit_web_view_new());

	webkit_web_view_load_uri(webview, appData->url);

	GtkEventController* eventController = gtk_event_controller_key_new();
	g_signal_connect_object(eventController, "key-pressed", G_CALLBACK(keypress), webview, G_CONNECT_SWAPPED);

	gtk_window_set_child(window, GTK_WIDGET(webview));
	gtk_window_set_title(window, appData->title);
	gtk_window_set_default_size(window, appData->width, appData->height);
	gtk_window_set_resizable(window, true);
	gtk_widget_add_controller(GTK_WIDGET(window), eventController);

	gtk_window_present(window);
}

int parseArguments(int argc, const char* const* argv, int* urlIndex, int* titleIndex, int* width, int* height) 
{
	*width = 1280;
	*height = 720;
	*titleIndex = -1;

	if (argc < 2)
		return 1;

	if (argc > 2 && argc % 2 != 0)
		return 1;

	for (int i = 1; i < argc; i++) 
	{
		if (!strcmp(argv[i], "--title") || !strcmp(argv[i], "-t")) 
		{
			*titleIndex = ++i;
			continue;
		}

		if (!strcmp(argv[i], "--width") || !strcmp(argv[i], "-w")) 
		{
			*width = atoi(argv[++i]);
			continue;
		}

		if (!strcmp(argv[i], "--height") || !strcmp(argv[i], "-h")) 
		{
			*height = atoi(argv[++i]);
			continue;
		}

		*urlIndex = i;
	}
	
	return 0;
}

int main(int argc, const char* const* argv) 
{
	int urlIndex, titleIndex, width, height;

	if (parseArguments(argc, argv, &urlIndex, &titleIndex, &width, &height)) 
	{
		printf(
			"Invalid arguments.\n\n"
			"Usage: webkitgtk-window <url> [options]\n"
			"\nOptions:\n"
			"\t --title,-t Sets the window title. (default: \"WebkitGtk Window\")\n"
			"\t --width,-w Sets the window width. (default: 1280)\n"
			"\t --height,-h Sets the window height. (default: 720)\n"
		);

		return 1;
	}

	struct AppData appData = 
	{
		.url = argv[urlIndex],
		.title = (titleIndex != -1) ? argv[titleIndex] : "WebkitGtk Window",
		.width = width,
		.height = height
	};
	
	GtkApplication* app = gtk_application_new(NULL, G_APPLICATION_DEFAULT_FLAGS);

	g_signal_connect(app, "activate", G_CALLBACK(activate), &appData);

	int status = g_application_run(G_APPLICATION(app), 0, NULL);
	g_object_unref(app);

	return status;
}
