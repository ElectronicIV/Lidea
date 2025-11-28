#include <memory>

#include "global.hpp"

OverlayMain *OVERLAY_MAIN;

void Window::init() {
    player = std::make_unique<VideoPlayer>();
    OVERLAY_MAIN = BUILDER->get_widget_derived<OverlayMain>(BUILDER, "box_main");
    OVERLAY_MAIN->init();

    show();
}

bool Window::on_close_request() {
    player.reset();
    APP->quit();
    return false;
}
