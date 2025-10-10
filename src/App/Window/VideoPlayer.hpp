#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include "gtkmm/button.h"
#include <gtkmm/picture.h>
#include <gtkmm/scale.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

class VideoPlayer {
private:
    GstElement      *playbin   = nullptr;
    GdkPaintable    *paintable = nullptr;
    GstState         state     = GST_STATE_NULL;
    gint64           duration  = GST_CLOCK_TIME_NONE;
    sigc::connection slider_conn;
    sigc::connection ui_refresh_conn;
    GstBus          *bus       = nullptr;

    Glib::RefPtr<Gtk::Picture> picture;
    Glib::RefPtr<Gtk::Scale>   slider;
    Glib::RefPtr<Gtk::Button>  toggle_playback;
public:
    VideoPlayer(Glib::RefPtr<Gtk::Builder> builder);
    ~VideoPlayer();

    void play()  {
        gst_element_set_state(playbin, GST_STATE_PLAYING);
        toggle_playback->set_icon_name("media-playback-start"); // ▶️
    }
    void pause() {
        gst_element_set_state(playbin, GST_STATE_PAUSED);
        toggle_playback->set_icon_name("media-playback-pause"); // ⏸️
    }
    void stop()  {
        gst_element_set_state(playbin, GST_STATE_READY);
        toggle_playback->set_icon_name("media-playback-start"); // ▶️
    }
    void seek();
    bool refresh_ui();

    bool is_playing() const { return state == GST_STATE_PLAYING; }
private:
    // callback for error messages
    static void error_cb(GstBus */*bus*/, GstMessage *msg, VideoPlayer *vp) {
        GError *err = nullptr;
        gchar *debug_info = nullptr;
        gst_message_parse_error(msg, &err, &debug_info);
        g_printerr("Error received from element %s: %s\n",
            GST_OBJECT_NAME(msg->src),
            err ? err->message : "unknown"
        );
        g_printerr("Debugging information: %s\n",
            debug_info ? debug_info : "none"
        );
        g_clear_error(&err);
        g_free(debug_info);
        gst_element_set_state(vp->playbin, GST_STATE_READY);
    }

    // Callback for end-of-stream messages
    static void eos_cb(GstBus */*bus*/, GstMessage *, VideoPlayer *vp) {
        g_print("End-Of-Stream reached.\n");
        gst_element_set_state(vp->playbin, GST_STATE_READY);
    }

    // Callback for state-changed messages
    static void state_changed_cb(GstBus */*bus*/, GstMessage *msg, VideoPlayer *vp) {
        GstState old_state, new_state, pending_state;
        gst_message_parse_state_changed(
            msg,
            &old_state,
            &new_state,
            &pending_state);
        if (GST_MESSAGE_SRC(msg) == GST_OBJECT(vp->playbin)) {
            vp->state = new_state;
            g_print("Change state from %s set to %s\n",
                gst_element_state_get_name(old_state),
                gst_element_state_get_name(new_state)
            );
            if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED)
                vp->refresh_ui();
        }
    }
};
