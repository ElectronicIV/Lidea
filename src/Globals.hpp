#pragma once

#include <memory>

#include <gtkmm/builder.h>

#include "App/App.hpp"
#include "App/Builder.hpp"
#include "App/Window/Window.hpp"
#include "App/Window/OverlayMain/OverlayMain.hpp"
#include "App/Window/OverlayMain/StackCategories/StackCategories.hpp"
#include "Request/Request.hpp"

extern std::unique_ptr<Builder> BUILDER;
extern std::unique_ptr<App> APP;
extern Window *WINDOW;
extern std::unique_ptr<VideoPlayer> PLAYER;
extern OverlayMain *OVERLAY_MAIN;
extern StackCategories *STACK_CATEGORIES;
extern std::unique_ptr<APIClient> API_CLIENT;
