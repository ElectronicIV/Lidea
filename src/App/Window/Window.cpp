#include "Window.hpp"

bool Window::on_close_request() {
    _player.reset();
    _overlay_main.reset();
    _app->quit();
    return false;
}

void Window::init() {
    _player = std::make_unique<VideoPlayer>(_builder, _app, this);
    _overlay_main = std::make_unique<OverlayMain>(_builder, this);

    Glib::RefPtr<Gtk::Button> button_quit = _builder->get_object<Gtk::Button>("button_quit");
    g_assert(button_quit);
    button_quit->signal_clicked().connect([this]() {
        this->close();
    });

    show();
    _player->play();
}
