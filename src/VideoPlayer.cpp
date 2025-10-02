#include "VideoPlayer.hpp"

VideoPlayer::VideoPlayer(Glib::RefPtr<Gtk::Picture> pic) : picture(pic) {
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

VideoPlayer::~VideoPlayer() {
    if (playbin) {
        gst_element_set_state(playbin, GST_STATE_NULL);
        gst_object_unref(playbin);
        playbin = nullptr;
    }
    if (paintable) {
        g_object_unref(paintable);
        paintable = nullptr;
    }
    // Note: sink is unreffed by playbin
}
