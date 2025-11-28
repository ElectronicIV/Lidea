#include <memory>

#include "App/Window/VideoPlayer/VideoPlayer.hpp"
#include "Globals.hpp"

OverlayMain *OVERLAY_MAIN;
std::unique_ptr<VideoPlayer> PLAYER;

void Window::init() {
    PLAYER = std::make_unique<VideoPlayer>();
    OVERLAY_MAIN = BUILDER->get_derived<OverlayMain>("box_main");
    OVERLAY_MAIN->init();

    show();
}

bool Window::on_close_request() {
    PLAYER.reset();
    APP->quit();
    return false;
}
