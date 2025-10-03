#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/picture.h>
#include <gtkmm/scale.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

class VideoPlayer {
private:
    GstElement                *playbin   = nullptr;
    GstElement                *sink      = nullptr;
    GdkPaintable              *paintable = nullptr;
    GstState                   state     = GST_STATE_NULL;
    gint64                     duration  = GST_CLOCK_TIME_NONE;
    sigc::connection           slider_conn;
    sigc::connection           ui_refresh_conn;

    Glib::RefPtr<Gtk::Picture> _picture;
    Glib::RefPtr<Gtk::Scale>   _slider;
public:
    VideoPlayer(Glib::RefPtr<Gtk::Picture> picture, Glib::RefPtr<Gtk::Scale> slider);
    ~VideoPlayer();

    void play()  { gst_element_set_state(playbin, GST_STATE_PLAYING); }
    void pause() { gst_element_set_state(playbin, GST_STATE_PAUSED); }
    void stop()  { gst_element_set_state(playbin, GST_STATE_READY); }
    void seek();
    bool refresh_ui();
};
