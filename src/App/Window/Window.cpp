#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

#include "StackCategories/StackCategories.hpp"
#include "Window.hpp"

bool Window::on_close_request() {
    _player.reset();
    _app->quit();
    return false;
}

void Window::init() {
    _player = std::make_unique<VideoPlayer>(_builder);
    setup_video_player_actions();

    StackCategories *stackCategories =
        _builder->get_widget_derived<StackCategories>(_builder, "stack_categories");
    g_assert(stackCategories);
    stackCategories->init();

    show();
    _player->play();
}

void Window::setup_video_player_actions() {
    Glib::RefPtr<Gio::SimpleAction> action_play = Gio::SimpleAction::create("toggle_playback");
    action_play->signal_activate().connect(
        [this](const Glib::VariantBase&) {
            if (_player->is_playing())
                _player->pause();
            else
                _player->play();
        }
    );
    _app->add_action(action_play);
    _app->set_accels_for_action("app.toggle_playback", {"space"});

    Glib::RefPtr<Gio::SimpleAction> action_stop = Gio::SimpleAction::create("stop");
    action_stop->signal_activate().connect(
        [this](const Glib::VariantBase&) {
            _player->stop();
        }
    );
    _app->add_action(action_stop);
    _app->set_accels_for_action("app.stop", {"s"});
}
