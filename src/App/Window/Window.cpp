#include "Window.hpp"
#include "global.hpp"
#include "Logger.hpp"

bool Window::on_close_request() {
    player.reset();
    _app->quit();
    return false;
}

void Window::init() {
    player = std::make_unique<VideoPlayer>(_builder, _app, this);

    overlay_main = _builder->get_widget_derived<OverlayMain>(_builder, "box_main", this);
    g_assert(overlay_main);
    overlay_main->init();

    Glib::RefPtr<Gtk::Button> button_quit = _builder->get_object<Gtk::Button>("button_quit");
    g_assert(button_quit);
    button_quit->signal_clicked().connect([this]() {
        this->close();
    });

    show();
    if (s)
        if (!player->set_uri(*s))
            LOG_PERROR("Could not set video uri: {}", *s);
}
