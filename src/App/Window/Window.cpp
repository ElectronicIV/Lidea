#include "Window.hpp"

Window::Window(Gtk::Application *app, Glib::RefPtr<Gtk::Builder> builder):
_app(app),
_builder(builder) {
    _self = builder->get_object<Gtk::ApplicationWindow>("window_main");
    g_assert(_self);

    _player = std::make_unique<VideoPlayer>(_builder);

    _self->signal_close_request().connect(
        [this]() {
            _player.reset();
            _app->quit();
            return false;
        },
        false
    );
}

void Window::run() {
    _self->show();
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


void Window::setup_stack_categories() {
    _categoryButtons = {
        std::make_pair("stack_page_movies", _builder->get_object<Gtk::Button>("button_movies")),
        std::make_pair("stack_page_series", _builder->get_object<Gtk::Button>("button_series")),
        std::make_pair("stack_page_musics", _builder->get_object<Gtk::Button>("button_music")),
        std::make_pair("stack_page_images", _builder->get_object<Gtk::Button>("button_images"))
    };

    // Get the stack containing the category pages
    Glib::RefPtr<Gtk::Stack> stack = _builder->get_object<Gtk::Stack>("stack_categories");
    g_assert(stack);

    // Connect button signals
    for (size_t i = 0; i < _categoryButtons.size(); ++i) {
        g_assert(_categoryButtons[i].second);
        std::string name = _categoryButtons[i].first;
        _categoryButtons[i].second->signal_clicked().connect(
            [stack, name]() {
                Gtk::Widget *child = stack->get_child_by_name(name);
                if (child)
                    stack->set_visible_child(*child);
                else
                    g_warning("No child found in stack_categories with property \"name\": %s", name.c_str());
            }
        );
    }
}
