#include <cstddef>
#include <format>
#include <glibmm.h>
#include <gtkmm/gestureclick.h>
#include <string>

#include "VideoPlayer.hpp"
#include "gdk/gdk.h"
#include "Logger.hpp"
#include "gtkmm/eventcontrollerkey.h"
#include "gtkmm/eventcontrollermotion.h"
#include "gtkmm/label.h"
#include "sigc++/connection.h"

VideoPlayer::VideoPlayer(Glib::RefPtr<Gtk::Builder> builder, Gtk::Application *app, Gtk::Window *window):
    _builder(builder),
    _app(app),
    _window(window) {
    // UI elements from builder
    control_bar = _builder->get_object<Gtk::Box>("video_control_bar");
    LOG_ASSERT(control_bar);
    hide_ui();
    set_ui_opacity(0.0);

    slider = builder->get_object<Gtk::Scale>("video_slider");
    LOG_ASSERT(slider);
    slider_conn = slider->signal_value_changed().connect(
        [this]() { seek(); },
        false
    );

    duration = builder->get_object<Gtk::Label>("video_timer");
    LOG_ASSERT(duration);
    duration->set_label("0");

    videoArea = builder->get_object<Gtk::Picture>("video_area");
    LOG_ASSERT(videoArea);

    btn_playback = builder->get_object<Gtk::Button>("button_toggle_playback");
    LOG_ASSERT(btn_playback);

    menu = Gio::Menu::create();
    menu->append("Loop", "app.loop");
    menu->append("Toggle play/pause", "app.toggle_playback");
    menu->append("Stop", "app.stop");
    menu->append("Toggle fullscreen", "app.toggle_fullscreen");
    popover_menu.set_menu_model(menu);
    popover_menu.set_parent(*videoArea);

    // Video sink
    playback_handler = std::make_unique<PlaybackHandler>(videoArea, [this]() { refresh_ui(); });

    // Actions for playback control
    setup_actions();

    // Periodic UI refresh;
    ui_refresh_conn = Glib::signal_timeout().connect(
        [this]() { return refresh_ui(); },
        1000
    );
}

void VideoPlayer::toggle_fullscreen() {
    if (_window->is_fullscreen())
        _window->unfullscreen();
    else
        _window->fullscreen();
}

void VideoPlayer::toggle_playback() {
    if (is_playing())
        pause();
    else
        play();
}

void VideoPlayer::setup_actions() {
    {
        Glib::RefPtr<Gtk::GestureClick> gesture = Gtk::GestureClick::create();
        gesture->signal_pressed().connect(
            [this](int n_press, double /*x*/, double /*y*/) {
                static sigc::connection click_timeout;

                // Cancel any pending timeout
                if (click_timeout.connected())
                    click_timeout.disconnect();

                // Handle click after user stops spamming
                click_timeout = Glib::signal_timeout().connect(
                    [this, n_press]() {
                        show_ui();
                        if (n_press & 0x1)
                            toggle_playback();
                        if (n_press & 0x2)
                            toggle_fullscreen();
                        return false;
                    },
                    250 // ms
                );
            }
        );
        videoArea->add_controller(gesture);
    }
    {
        auto gesture = Gtk::GestureClick::create();
        gesture->signal_pressed().connect(
            [this](int /*n_press*/, double /*x*/, double /*y*/) {
                // Cancel any pending timeout
                if (timer.connected())
                    timer.disconnect();

                timer = Glib::signal_timeout().connect(
                    [this]() {
                        LOG_PRINT("click\n");
                        hide_ui();
                        return true;
                    },
                    2000  // ms
                );
            }
        );

        videoArea->add_controller(gesture);
    }
    {
        auto motion = Gtk::EventControllerMotion::create();
        motion->signal_motion().connect(
            [this](double x, double y) {

                if (coord.first == -1)
                    coord.first = x;
                if (coord.second == -1)
                    coord.second = y;

                coord_chk.first = x;
                coord_chk.second = y;

                timer = Glib::signal_timeout().connect(
                    [this]() {
                        if (coord == coord_chk)
                            hide_ui();
                        return false;
                    },
                    2000  // ms
                    );
                coord = coord_chk;
                }
            );
        videoArea->add_controller(motion);
    }
    {
        auto key = Gtk::EventControllerKey::create();
        key->signal_key_pressed().connect(
            [this](guint /*x*/, guint /*y*/, Gdk::ModifierType /*type*/) {
                // Cancel any pending timeout
                if (timer.connected())
                    timer.disconnect();

                timer = Glib::signal_timeout().connect(
                    [this]() {
                        hide_ui();
                        return true;
                    }, 2000
                );
                return false;
            }, false
        );

        videoArea->add_controller(key);
    }
    {
        Glib::RefPtr<Gtk::GestureClick> gesture = Gtk::GestureClick::create();
        gesture->set_button(GDK_BUTTON_SECONDARY);
        gesture->signal_pressed().connect(
            [this](int /*n_press*/, double x, double y) {
                show_ui();
                popover_menu.set_pointing_to(Gdk::Rectangle{static_cast<int>(x), static_cast<int>(y), 1, 1});
                popover_menu.popup();
            }
        );
        videoArea->add_controller(gesture);
    }

    _app->add_action(
        "toggle_playback",
        [this]() {
            show_ui();
            toggle_playback();
        }
    );
    _app->set_accels_for_action("app.toggle_playback", {"space"});

    _app->add_action("stop",
        [this]() {
            show_ui();
            stop();
        }
    );
    _app->set_accels_for_action("app.stop", {"s"});

    _app->add_action(
        "toggle_fullscreen",
        [this]() {
            show_ui();
            toggle_fullscreen();
        }
    );
    _app->set_accels_for_action("app.toggle_fullscreen", {"f"});

    _app->add_action(
        "loop",
        [this]() {
            show_ui();
            playback_handler->toggle_loop();
        }
    );
    _app->set_accels_for_action("app.loop", {"l"});

    _app->add_action(
        "forward",
        [this]() {
            show_ui();
            if (!playback_handler->get_current().fetch())
                return;
            const gint64 current = playback_handler->get_current().get();
            playback_handler->seek(current + 5 * GST_SECOND);
            slider->set_value(static_cast<gdouble>(current + 5 * GST_SECOND) / GST_SECOND);
        }
    );
    _app->set_accels_for_action("app.forward", {"Right"});

    _app->add_action(
        "rewind",
        [this]() {
            show_ui();
            if (!playback_handler->get_current().fetch())
                return;
            const gint64 current = playback_handler->get_current().get();
            if (current < 5 * GST_SECOND) {
                playback_handler->seek(static_cast<gint64>(0));
                slider->set_value(0);
            } else {
                playback_handler->seek(current - 5 * GST_SECOND);
                slider->set_value(static_cast<gdouble>(current - 5 * GST_SECOND) / GST_SECOND);
            }
        }
    );
    _app->set_accels_for_action("app.rewind", {"Left"});
}


VideoPlayer::~VideoPlayer() {
    if (ui_refresh_conn.connected())
        ui_refresh_conn.disconnect();
}

void VideoPlayer::play()  {
    playback_handler->state_play();
    btn_playback->set_icon_name("media-playback-pause"); // ▶️
}
void VideoPlayer::pause() {
    playback_handler->state_pause();
    btn_playback->set_icon_name("media-playback-start"); // ⏸️
}
void VideoPlayer::stop()  {
    playback_handler->state_stop();
    btn_playback->set_icon_name("media-playback-start"); // ▶️
}

void VideoPlayer::seek() {
    if (!slider)
        return;
    const gdouble value = slider->get_value();
    playback_handler->seek(value);
}

static
std::string time_to_string(size_t time) {
    size_t hours = time / 3600;
    time %= 3600;
    size_t minutes = time / 60;
    time %= 60;
    size_t seconds = time;
    std::string output = "";

    if (hours) {
        output += std::format("{}:", hours);
        if (!minutes)
            output += "00:";
    }
    if (minutes)
        output += std::format("{}:", minutes);
    output += std::format("{}", seconds);
    return output;
}

bool VideoPlayer::set_uri(const std::string& uri) {
    return playback_handler->set_uri(uri);
}

bool VideoPlayer::is_playing() const { return playback_handler->is_playing(); }

bool VideoPlayer::refresh_ui() {
    if (!playback_handler->is_playing())
        return true;

    if (!GST_IS_DISCOVERER_VIDEO_INFO(playback_handler->get_stream_info())
        && gst_discoverer_info_get_duration(playback_handler->get_info()) != 0)
            if (!playback_handler->get_duration().is_valid()) {
                if (!playback_handler->get_duration().fetch())
                    LOG_ERROR("Could not query current duration.");

                LOG_INFO("Video Duration: {} seconds", playback_handler->get_duration().get_seconds());
                slider->set_range(0, playback_handler->get_duration().get_seconds());
            }
    if (playback_handler->get_current().fetch()) {
        if (slider_conn.connected()) {
            size_t dur = playback_handler->get_duration().get_seconds();
            size_t cur = playback_handler->get_current().get_seconds();
            slider_conn.block();
            slider->set_value(cur);
            slider_conn.unblock();
            std::string s = std::format("{}/{}", time_to_string(cur), time_to_string(dur));
            duration->set_label(s);
        } else
            LOG_ERROR("slider connection not established");
    } else
        LOG_ERROR("could not query current position");

    return true;
}

void VideoPlayer::show_ui() {
    control_bar->show();
}

void VideoPlayer::set_ui_opacity(double opacity) {
    control_bar->set_opacity(opacity);
}

void VideoPlayer::hide_ui() {
    control_bar->hide();
}
