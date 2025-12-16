#pragma once

#include <memory>

#include <gtkmm/builder.h>

#include "GUI/App.hpp"
#include "GUI/Builder.hpp"
#include "GUI/Window/Window.hpp"
#include "GUI/Window/OverlayMain/OverlayMain.hpp"
#include "GUI/Window/OverlayMain/StackCategories/StackCategories.hpp"
#include "Request/Request.hpp"
#include "SignalHub.hpp"

extern std::weak_ptr<Builder> BUILDER;
extern std::weak_ptr<App> APP;
extern Window *WINDOW;
extern std::weak_ptr<VideoPlayer> PLAYER;
extern OverlayMain *OVERLAY_MAIN;
extern StackCategories *STACK_CATEGORIES;
extern std::weak_ptr<APIClient> API_CLIENT;
extern std::weak_ptr<SignalHub> SIGNAL_HUB;