#pragma once

#include <gdk/gdk.h>
#include <gst/gst.h>
#include <gst/pbutils/pbutils.h>
#include <gtkmm/picture.h>
#include <memory>
#include <string>
#include <utility>

using func_update_t = std::function<bool(GstElement *element, GstFormat format, gint64 *cur)>;

struct VideoTime {
private:
    func_update_t _update;
    GstElement *_playbin = nullptr;
    gint64 _time         = GST_CLOCK_TIME_NONE;

public:
    VideoTime(func_update_t update, GstElement *playbin)
        : _update(std::move(update))
        , _playbin(playbin) {}
    bool
    is_valid() const {
        return GST_CLOCK_TIME_IS_VALID(_time);
    }
    void
    invalidate() {
        _time = GST_CLOCK_TIME_NONE;
    }
    bool
    fetch() {
        return _update(_playbin, GST_FORMAT_TIME, &_time);
    }
    gint64
    get() const {
        return _time;
    }
    gdouble
    get_seconds() const {
        return static_cast<gdouble>(_time) / GST_SECOND;
    }
};

class PlaybackHandler {
private:
    std::unique_ptr<GstElement, decltype(&gst_object_unref)> playbin{ nullptr, &gst_object_unref };
    std::unique_ptr<GdkPaintable, decltype(&g_object_unref)> paintable{ nullptr, &g_object_unref };
    GstState state = GST_STATE_NULL;
    std::unique_ptr<GstDiscoverer, decltype(&gst_object_unref)> disc{ nullptr, &gst_object_unref };
    std::unique_ptr<GstDiscovererInfo, decltype(&gst_object_unref)> info{ nullptr,
                                                                          &gst_object_unref };
    std::unique_ptr<GstDiscovererStreamInfo, decltype(&gst_object_unref)> sinfo{
        nullptr,
        &gst_object_unref
    };
    std::unique_ptr<VideoTime> duration;
    std::unique_ptr<VideoTime> current;

    sigc::signal<void()> _signal_state_changed;

    bool loop = false;

    // callback for error messages
    static void
    error_cb(GstBus * /*bus*/, GstMessage *msg, PlaybackHandler *pbh);
    // Callback for end-of-stream messages
    static void
    eos_cb(GstBus * /*bus*/, GstMessage *, PlaybackHandler *pbh);
    // Callback for state-changed messages
    static void
    state_changed_cb(GstBus * /*bus*/, GstMessage *msg, PlaybackHandler *pbh);

public:
    PlaybackHandler(
        Glib::RefPtr<Gtk::Picture> &videoArea,
        const std::function<void()> &on_state_changed
    );
    ~PlaybackHandler() = default;

    [[nodiscard]]
    bool
    set_uri(std::string uri);
    void
    state_play() {
        gst_element_set_state(playbin.get(), GST_STATE_PLAYING);
    }
    void
    state_pause() {
        gst_element_set_state(playbin.get(), GST_STATE_PAUSED);
    }
    void
    state_stop() {
        gst_element_set_state(playbin.get(), GST_STATE_READY);
    }
    void
    state_null() {
        gst_element_set_state(playbin.get(), GST_STATE_NULL);
    }
    void
    seek(gdouble seconds) {
        gst_element_seek_simple(
            playbin.get(),
            GST_FORMAT_TIME,
            static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH), // add GST_SEEK_FLAG_KEY_UNIT to seek to
                                                            // keyframes only
            static_cast<gint64>(seconds * GST_SECOND)
        );
    }
    void
    seek(gint64 time_ns) {
        gst_element_seek_simple(
            playbin.get(),
            GST_FORMAT_TIME,
            static_cast<GstSeekFlags>(GST_SEEK_FLAG_FLUSH), // add GST_SEEK_FLAG_KEY_UNIT to seek to
                                                            // keyframes only
            time_ns
        );
    }
    bool
    is_playing() const {
        return state == GST_STATE_PLAYING;
    }
    VideoTime &
    get_duration() const {
        return *duration;
    }
    VideoTime &
    get_current() const {
        return *current;
    }
    sigc::signal<void()> &
    signal_state_changed() {
        return _signal_state_changed;
    }
    void
    toggle_loop() {
        loop = !loop;
    }
    GstDiscovererInfo *
    get_info() {
        return info.get();
    }
    GstDiscovererStreamInfo *
    get_stream_info() {
        return sinfo.get();
    }
};
