#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm.h>
#pragma GCC diagnostic pop
#include <gst/gst.h>

class VideoPlayer {
public:
    VideoPlayer();
    ~VideoPlayer();

    void play() {
        gst_element_set_state(playbin, GST_STATE_PLAYING);
    }
    void pause() {
        gst_element_set_state(playbin, GST_STATE_PAUSED);
    }
    void stop() {
        gst_element_set_state(playbin, GST_STATE_READY);
    }

    void set_slider(Gtk::Scale *s) {
        slider = s;
    }
    void set_streams_list(Gtk::TextView *tv) {
        streams_list = tv;
    }
    GtkWidget *get_sink_widget_raw() {
        return sink_widget_raw;
    }

    bool refresh_ui();
    void seek();
    void connect_slider();

    bool start();

private:
    GstElement *     playbin         = nullptr;
    GstElement *     videosink       = nullptr;
    GtkWidget *      sink_widget_raw = nullptr;
    Gtk::Scale *     slider          = nullptr;
    Gtk::TextView *  streams_list    = nullptr;
    sigc::connection slider_conn;
    GstState         state           = GST_STATE_NULL;
    gint64           duration        = GST_CLOCK_TIME_NONE;
    GstBus *         bus             = nullptr;

    // callback for error messages
    static void error_cb(GstBus *, GstMessage *msg, VideoPlayer *vp) {
        GError *err = nullptr;
        gchar *debug_info = nullptr;
        gst_message_parse_error(msg, &err, &debug_info);
        g_printerr("Error received from element %s: %s\n",
            GST_OBJECT_NAME(msg->src),
            err ? err->message : "unknown");
        g_printerr("Debugging information: %s\n",
            debug_info ? debug_info : "none");
        g_clear_error(&err);
        g_free(debug_info);
        gst_element_set_state(vp->playbin, GST_STATE_READY);
    }

    // Callback for end-of-stream messages
    static void eos_cb(GstBus *, GstMessage *, VideoPlayer *vp) {
        g_print("End-Of-Stream reached.\n");
        gst_element_set_state(vp->playbin, GST_STATE_READY);
    }

    // Callback for state-changed messages
    static void state_changed_cb(GstBus *, GstMessage *msg, VideoPlayer *vp) {
        GstState old_state, new_state, pending_state;
        gst_message_parse_state_changed(
            msg,
            &old_state,
            &new_state,
            &pending_state);
        if (GST_MESSAGE_SRC(msg) == GST_OBJECT(vp->playbin)) {
            vp->state = new_state;
            g_print("State set to %s\n", gst_element_state_get_name(new_state));
            if (old_state == GST_STATE_READY && new_state == GST_STATE_PAUSED)
                vp->refresh_ui();
        }
    }
};
