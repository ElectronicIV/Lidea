#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/button.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

#include "App.hpp"

void App::on_activate() {
    _builder = Gtk::Builder::create_from_file("layout/builder.ui");

    // Main window setup
    Glib::RefPtr<Gtk::ApplicationWindow> window = _builder->get_object<Gtk::ApplicationWindow>("window_main");
    g_assert(window);
    add_window(*window);
        window->signal_close_request().connect(
        [this]() {
            _player.reset();
            quit();
            return false;
        },
        false
    );

    // Video player setup AFTER window to ensure proper GDK context
    _player = std::make_unique<VideoPlayer>(_builder);

    setup_actions();

    // Run
    window->show();
    _player->play();
}

void App::setup_actions() {
    Glib::RefPtr<Gtk::Button> toggle_playback = _builder->get_object<Gtk::Button>("button_toggle_playback");
    g_assert(toggle_playback);

    // --- Create the play/toggle action ---
    Glib::RefPtr<Gio::SimpleAction> action_play = Gio::SimpleAction::create("toggle_playback");
    action_play->signal_activate().connect(
        [this, toggle_playback](const Glib::VariantBase&) {
            if (_player->is_playing()) {
                _player->pause();
                toggle_playback->set_icon_name("media-playback-start"); // change to ▶️
            } else {
                _player->play();
                toggle_playback->set_icon_name("media-playback-pause"); // change to ⏸️
            }
        }
    );
    add_action(action_play);

    Glib::RefPtr<Gio::SimpleAction> action_stop = Gio::SimpleAction::create("stop");
    action_stop->signal_activate().connect(
        [this, toggle_playback](const Glib::VariantBase&) {
            _player->stop();
            toggle_playback->set_icon_name("media-playback-start"); // change to ▶️ when stopped
        }
    );
    add_action(action_stop);

    // Keyboard shortcuts
    set_accels_for_action("app.toggle_playback", {"space"});
    set_accels_for_action("app.stop", {"s"});
}
