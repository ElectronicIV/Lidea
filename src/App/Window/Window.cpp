#include <memory>

#include "Globals.hpp"
#include "Logger.hpp"
#include "Utils.hpp"

OverlayMain *OVERLAY_MAIN;
std::weak_ptr<VideoPlayer> PLAYER;

void Window::init() {
    player = utils::make_global(PLAYER);
    OVERLAY_MAIN = Builder::get_derived<OverlayMain>("box_main");
    OVERLAY_MAIN->init();

    show();
}

bool Window::on_close_request() {
    std::shared_ptr<App> app = APP.lock();
    if (!app) {
        LOG_ERROR("Impossible: App instance is expired");
        std::abort();
    }
    app->quit();
    return false;
}
