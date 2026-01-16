#include <cstddef>
#include <format>
#include <gdk/gdk.h>
#include <glibmm.h>
#include <gtkmm/eventcontrollerkey.h>
#include <gtkmm/eventcontrollermotion.h>
#include <gtkmm/gestureclick.h>
#include <sigc++/connection.h>
#include <string>

#include "Globals.hpp"
#include "Logger.hpp"
#include "Utils.hpp"

#include "PlaybackHandler.hpp"
#include "VideoPlayer.hpp"

/**
 * @brief Construct a new Video Player:: Video Player object
 *
 */
VideoPlayer::VideoPlayer() {
    overlay = Builder::get_object<Gtk::Overlay>("video_overlay");

    // UI elements from BUILDER
    control_bar = Builder::get_object<Gtk::Box>("video_control_bar");
    hide_ui();
    set_ui_opacity(0.0);

    slider = Builder::get_object<Gtk::Scale>("video_slider");
    slider_conn =
        slider->signal_value_changed().connect(sigc::mem_fun(*this, &VideoPlayer::seek), false);

    duration = Builder::get_object<Gtk::Label>("video_timer");
    duration->set_label("0");
    videoArea    = Builder::get_object<Gtk::Picture>("video_area");
    btn_playback = Builder::get_object<Gtk::Button>("button_toggle_playback");

    menu = Gio::Menu::create();
    menu->append("Loop", "app.loop");
    menu->append("Toggle play/pause", "app.toggle_playback");
    menu->append("Stop", "app.stop");
    menu->append("Toggle fullscreen", "app.toggle_fullscreen");
    popover_menu.set_menu_model(menu);
    popover_menu.set_parent(*videoArea);

    // Video sink
    playback_handler = std::make_unique<PlaybackHandler>(videoArea, [this]() {
        refresh_ui();
    });

    // Actions for playback control
    setup_actions();

    // Periodic UI refresh;
    ui_refresh_conn =
        Glib::signal_timeout().connect(sigc::mem_fun(*this, &VideoPlayer::refresh_ui), 1000);
}

/**
 * @brief toggle the fullscreen
 *
 */
void
VideoPlayer::toggle_fullscreen() {
    if (WINDOW->is_fullscreen())
        WINDOW->unfullscreen();
    else
        WINDOW->fullscreen();
}

/**
 * @brief toggle playback
 *
 */
void
VideoPlayer::toggle_playback() {
    if (is_playing())
        pause();
    else
        play();
}

void
VideoPlayer::add_action(
    const std::string &group,
    const std::string &name,
    const std::string &key,
    const std::function<void()> &callback
) {
    Glib::RefPtr<Gtk::Shortcut> shortcut;
    action_group->add_action(name, callback);
    overlay->insert_action_group(group, action_group);
    shortcut = Gtk::Shortcut::create(
        Gtk::ShortcutTrigger::parse_string(key),
        Gtk::NamedAction::create(std::format("{}.{}", group, name))
    );
    controller->add_shortcut(shortcut);
}

void
VideoPlayer::setup_actions() {
    {
        Glib::RefPtr<Gtk::GestureClick> gesture = Gtk::GestureClick::create();
        gesture->signal_pressed().connect([this](
                                              int n_press,
                                              double /*x*/,
                                              double /*y*/
                                          ) {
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
        });
        videoArea->add_controller(gesture);
    }
    {
        auto gesture = Gtk::GestureClick::create();
        gesture->signal_pressed().connect([this](
                                              int /*n_press*/,
                                              double /*x*/,
                                              double /*y*/
                                          ) {
            timer = Glib::signal_timeout().connect(
                [this]() {
                    LOG_PRINT("click\n");
                    hide_ui();
                    return true;
                },
                2000 // ms
            );
        });

        videoArea->add_controller(gesture);
    }
    {
        auto motion = Gtk::EventControllerMotion::create();
        motion->signal_motion().connect([this](double x, double y) {
            if (coord.first == -1)
                coord.first = x;
            if (coord.second == -1)
                coord.second = y;

            coord_chk.first  = x;
            coord_chk.second = y;

            timer = Glib::signal_timeout().connect(
                [this]() {
                    if (coord == coord_chk)
                        hide_ui();
                    return false;
                },
                2000 // ms
            );
            coord = coord_chk;
        });
        videoArea->add_controller(motion);
    }
    {
        auto key = Gtk::EventControllerKey::create();
        key->signal_key_pressed().connect(
            [this](
                guint /*x*/,
                guint /*y*/,
                Gdk::ModifierType /*type*/
            ) {
                timer = Glib::signal_timeout().connect(
                    [this]() {
                        hide_ui();
                        return true;
                    },
                    2000
                );
                return false;
            },
            false
        );

        videoArea->add_controller(key);
    }
    {
        Glib::RefPtr<Gtk::GestureClick> gesture = Gtk::GestureClick::create();
        gesture->set_button(GDK_BUTTON_SECONDARY);
        gesture->signal_pressed().connect([this](int /*n_press*/, double x, double y) {
            show_ui();
            popover_menu.set_pointing_to(
                Gdk::Rectangle{ static_cast<int>(x), static_cast<int>(y), 1, 1 }
            );
            popover_menu.popup();
        });
        videoArea->add_controller(gesture);
    }

    std::shared_ptr<App> app = APP.lock();

    app->add_action("toggle_playback", [this]() {
        show_ui();
        toggle_playback();
    });
    app->set_accels_for_action("app.toggle_playback", { "space" });

    app->add_action("stop", [this]() {
        show_ui();
        stop();
    });
    app->set_accels_for_action("app.stop", { "s" });

    app->add_action("toggle_fullscreen", [this]() {
        show_ui();
        toggle_fullscreen();
    });
    app->set_accels_for_action("app.toggle_fullscreen", { "f" });

    app->add_action("loop", [this]() {
        show_ui();
        playback_handler->toggle_loop();
    });
    app->set_accels_for_action("app.loop", { "l" });

    app->add_action("forward", [this]() {
        show_ui();
        if (!playback_handler->get_current().fetch())
            return;
        const gint64 current = playback_handler->get_current().get();
        playback_handler->seek(current + (5 * GST_SECOND));
        slider->set_value(static_cast<gdouble>(current + (5 * GST_SECOND)) / GST_SECOND);
    });
    app->set_accels_for_action("app.forward", { "Right" });

    app->add_action("rewind", [this]() {
        show_ui();
        if (!playback_handler->get_current().fetch())
            return;
        const gint64 current = playback_handler->get_current().get();
        if (current < 5 * GST_SECOND) {
            playback_handler->seek(static_cast<gint64>(0));
            slider->set_value(0);
        } else {
            playback_handler->seek(current - (5 * GST_SECOND));
            slider->set_value(static_cast<gdouble>(current - (5 * GST_SECOND)) / GST_SECOND);
        }
    });
    app->set_accels_for_action("app.rewind", { "Left" });
}

/**
 * @brief Destroy the Video Player:: Video Player object
 *
 */
VideoPlayer::~VideoPlayer() {
    stop();
    popover_menu.unparent();
}
/**
 * @brief start playing the video
 *
 */

void
VideoPlayer::play() {
    playback_handler->state_play();
    btn_playback->set_icon_name("media-playback-pause"); // ▶️
}

/**
 * @brief start pausing the video
 *
 */
void
VideoPlayer::pause() {
    playback_handler->state_pause();
    btn_playback->set_icon_name("media-playback-start"); // ⏸️
}

/**
 * @brief stop the video
 *
 */
void
VideoPlayer::stop() {
    playback_handler->state_stop();
    btn_playback->set_icon_name("media-playback-start"); // ▶️
}

/**
 * @brief change the position of the slider
 *
 */
void
VideoPlayer::seek() {
    if (!slider)
        return;
    const gdouble value = slider->get_value();
    playback_handler->seek(value);
}

/**
 * @brief set the video to the playback handler
 *
 * @param uri uri of the video
 * @return true success
 * @return false failure
 */
bool
VideoPlayer::set_uri(const std::string &uri) {
    return playback_handler->set_uri(uri);
}
/**
 * @brief return the state of the playback handler
 *
 * @return true it's playing
 * @return false it's not playing
 */
bool
VideoPlayer::is_playing() const {
    return playback_handler->is_playing();
}

/**
 * @brief refresh the ui of the playback handler
 *
 * @return true it's refreshed
 * @return false it isn't/couldn't refresh
 */
bool
VideoPlayer::refresh_ui() {
    if (!playback_handler->is_playing())
        return true;

    if (!GST_IS_DISCOVERER_VIDEO_INFO(playback_handler->get_stream_info()) &&
        gst_discoverer_info_get_duration(playback_handler->get_info()) != 0)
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
            duration->set_label(
                std::format(
                    "{}/{}",
                    utils::time_to_string(cur, dur >= 3600),
                    utils::time_to_string(dur)
                )
            );
        } else
            LOG_ERROR("slider connection not established");
    } else
        LOG_ERROR("could not query current position");

    return true;
}

/**
 * @brief show the ui
 *
 */
void
VideoPlayer::show_ui() {
    control_bar->show();
}

/**
 * @brief modify the opacity of the ui
 *
 * @param opacity new opacity to be set
 */
void
VideoPlayer::set_ui_opacity(double opacity) {
    control_bar->set_opacity(opacity);
}

/**
 * @brief hide the ui
 *
 */
void
VideoPlayer::hide_ui() {
    control_bar->hide();
}
