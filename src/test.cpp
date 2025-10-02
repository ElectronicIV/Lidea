#include <gtk/gtk.h>
#include <gst/gst.h>

class VideoPlayer {
private:
    GstElement *playbin;
    GstElement *sink;
    GdkPaintable *paintable;
    GtkWidget *picture;
public:
    VideoPlayer(GtkWidget *pic) : picture(pic) {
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
        gtk_picture_set_paintable(GTK_PICTURE(picture), paintable);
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

static void video_player_destroy(gpointer data) {
    delete (VideoPlayer*)data;
}

static void
activate (GtkApplication *app, gpointer /*user_data*/) {
    GtkBuilder *builder = gtk_builder_new_from_file("layout/builder.ui");

    // Get the main window
    GtkWindow *window = GTK_WINDOW(gtk_builder_get_object(builder, "main_window"));
    gtk_window_set_application(window, app);

    // Lookup the GtkPicture where the video should be displayed
    GtkWidget *picture = GTK_WIDGET(gtk_builder_get_object(builder, "video_area"));
    VideoPlayer* player = new VideoPlayer(picture);
    g_object_set_data_full(G_OBJECT(app), "video-player", player, &video_player_destroy);

    // Show window
    gtk_window_present(window);
    player->play();

    g_object_unref(builder);
}

int
main (int argc, char **argv) {
    gst_init (&argc, &argv);
    GtkApplication *app;
    int status;

    app = gtk_application_new("eu.epitech.lidea", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    gst_deinit();

    return status;
}
