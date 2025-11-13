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

    show();
    if (s)
        if (!player->set_uri(*s))
            LOG_PERROR("Could not set video uri: {}", *s);
}
