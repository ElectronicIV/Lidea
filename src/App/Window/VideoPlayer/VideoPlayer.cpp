#include <iostream>

#include <glibmm.h>

#include "VideoPlayer.hpp"

VideoPlayer::VideoPlayer(Glib::RefPtr<Gtk::Builder> builder, Gtk::Application *app):
    _builder(builder),
    _app(app) {
    // UI elements from builder
    slider = builder->get_object<Gtk::Scale>("video_slider");
    g_assert(slider);
    slider_conn = slider->signal_value_changed().connect(
        [this]() { seek(); },
        false
    );

    videoArea = builder->get_object<Gtk::Picture>("video_area");
    g_assert(videoArea);
    toggle_playback = builder->get_object<Gtk::Button>("button_toggle_playback");
    g_assert(toggle_playback);

    // Video sink
    playback_handler = std::make_unique<PlaybackHandler>(videoArea, [this]() { refresh_ui(); });
    playback_handler->set_uri("file:///home/electronicv/Videos/Kita Ikuyo dances to doodle song.mkv");

    // Actions for playback control
    setup_actions();

    // Periodic UI refresh;
    ui_refresh_conn = Glib::signal_timeout().connect(
        [this]() { return refresh_ui(); },
        1000
    );
}


void VideoPlayer::setup_actions() {
    Glib::RefPtr<Gio::SimpleAction> action_play = Gio::SimpleAction::create("toggle_playback");
    action_play->signal_activate().connect(
        [this](const Glib::VariantBase&) {
            if (is_playing())
                pause();
            else
                play();
        }
    );
    _app->add_action(action_play);
    _app->set_accels_for_action("app.toggle_playback", {"space"});

    Glib::RefPtr<Gio::SimpleAction> action_stop = Gio::SimpleAction::create("stop");
    action_stop->signal_activate().connect(
        [this](const Glib::VariantBase&) {
            stop();
        }
    );
    _app->add_action(action_stop);
    _app->set_accels_for_action("app.stop", {"s"});
}


VideoPlayer::~VideoPlayer() {
    if (ui_refresh_conn.connected())
        ui_refresh_conn.disconnect();
}

void VideoPlayer::play()  {
    playback_handler->state_play();
    toggle_playback->set_icon_name("media-playback-start"); // ▶️
}
void VideoPlayer::pause() {
    playback_handler->state_pause();
    toggle_playback->set_icon_name("media-playback-pause"); // ⏸️
}
void VideoPlayer::stop()  {
    playback_handler->state_stop();
    toggle_playback->set_icon_name("media-playback-start"); // ▶️
}

bool VideoPlayer::is_playing() const { return playback_handler->is_playing(); }


bool VideoPlayer::refresh_ui() {
    if (!playback_handler->is_playing())
        return true;

    if (!playback_handler->get_duration().is_valid()) {
        if (!playback_handler->get_duration().fetch())
            g_printerr("Could not query current duration.\n");
        std::cerr << "Video Duration: " << playback_handler->get_duration().get_seconds() << " seconds" << std::endl;
        slider->set_range(0, playback_handler->get_duration().get_seconds());
    }
    if (playback_handler->get_current().fetch()) {
        if (slider_conn.connected()) {
            slider_conn.block();
            slider->set_value(static_cast<gdouble>(playback_handler->get_current().get()) / GST_SECOND);
            slider_conn.unblock();
        } else
            std::cerr << "slider connection not established" << std::endl;
    } else
        std::cerr << "could not query current position" << std::endl;

    return true;
}

void VideoPlayer::seek() {
    if (!slider)
        return;
    const gdouble value = slider->get_value();
    std::cerr << "Seeking to " << value << " seconds" << std::endl;
    playback_handler->seek(value);
}
