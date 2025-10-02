#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/picture.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

class VideoPlayer {
private:
    GstElement *playbin;
    GstElement *sink;
    GdkPaintable *paintable;
    Glib::RefPtr<Gtk::Picture> picture;
public:
    VideoPlayer(Glib::RefPtr<Gtk::Picture> pic);
    ~VideoPlayer();

    void play()  { gst_element_set_state(playbin, GST_STATE_PLAYING); }
    void pause() { gst_element_set_state(playbin, GST_STATE_PAUSED); }
    void stop()  { gst_element_set_state(playbin, GST_STATE_READY); }
};
