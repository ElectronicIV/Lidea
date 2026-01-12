#include <memory>

#include "Globals.hpp"
#include "Logger.hpp"
#include "Utils.hpp"

OverlayMain *OVERLAY_MAIN;
std::weak_ptr<VideoPlayer> PLAYER;

/**
 * @brief init the main window
 *
 */
void Window::init() {
    SIGNAL_HUB.lock()->signal_quit().connect(
        sigc::mem_fun(*this, &Window::close)
    );

    player = utils::make_global(PLAYER);
    OVERLAY_MAIN = Builder::get_derived<OverlayMain>("box_main");
    OVERLAY_MAIN->init();

    show();
}

/**
 * @brief close the window when a request happen
 *
 * @return true the window isn't closed
 * @return false the window is closed
 */
bool Window::on_close_request() {
    std::shared_ptr<App> app = APP.lock();
    if (!app) {
        LOG_ERROR("Impossible: App instance is expired");
        std::abort();
    }
    app->quit();
    return false;
}
