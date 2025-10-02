#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

class VideoPlayer {
private:
    GstElement *playbin;
    GstElement *sink;
    GdkPaintable *paintable;
    Glib::RefPtr<Gtk::Picture> picture;
public:
    VideoPlayer(Glib::RefPtr<Gtk::Picture> pic) : picture(pic) {
        // --- GStreamer setup ---
        sink = gst_element_factory_make("gtk4paintablesink", "gtk_sink");
        g_assert(sink);

        playbin = gst_element_factory_make("playbin", "player");
        g_assert(playbin);

        g_object_set(playbin, "video-sink", sink, NULL);
        g_object_set(playbin, "uri", "file:///home/electronicv/Videos/Shrek.avi", NULL);

        g_object_get(sink, "paintable", &paintable, NULL);
        g_assert(paintable);

        // Attach paintable to GtkPicture loaded from UI
        picture->set_paintable(Glib::wrap(paintable, true));
    }
    ~VideoPlayer() {
        if (playbin) {
            gst_element_set_state(playbin, GST_STATE_NULL);
            gst_object_unref(playbin);
            playbin = nullptr;
        }
        if (paintable) {
            g_object_unref(paintable);
            paintable = nullptr;
        }
    }

    void play()  { gst_element_set_state(playbin, GST_STATE_PLAYING); }
    void pause() { gst_element_set_state(playbin, GST_STATE_PAUSED); }
    void stop()  { gst_element_set_state(playbin, GST_STATE_READY); }
};

static void
activate (Glib::RefPtr<Gtk::Application> app) {
    Glib::RefPtr<Gtk::Builder> builder = Gtk::Builder::create_from_file("layout/builder.ui");

    // Get the main window
    Glib::RefPtr<Gtk::ApplicationWindow> window = builder->get_object<Gtk::ApplicationWindow>("main_window");
    window->set_application(app);

    // Lookup the GtkPicture where the video should be displayed
    Glib::RefPtr<Gtk::Picture> picture = builder->get_object<Gtk::Picture>("video_area");
    VideoPlayer* player = new VideoPlayer(picture);

    window->signal_close_request().connect([player, app]() {
        delete player;
        app->quit();
        return false;
    }, false);

    // Show window
    window->show();
    player->play();
}

int
main (int argc, char **argv) {
    gst_init (&argc, &argv);

    auto app = Gtk::Application::create("eu.epitech.lidea");
    app->signal_activate().connect([app]() {
        activate(app);
    });

    int status = app->run(argc, argv);
    gst_deinit();

    return status;
}
