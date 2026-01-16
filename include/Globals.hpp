#pragma once

#include <memory>

#include <gtkmm/builder.h>

#include "GUI/App.hpp"
#include "Builder.hpp" // IWYU pragma: export
#include "GUI/Window/Window.hpp"
#include "GUI/Window/VideoPlayer/VideoPlayer.hpp"
#include "GUI/Window/OverlayMain/OverlayMain.hpp"
#include "GUI/Window/OverlayMain/StackCategories/StackCategories.hpp"
#include "GUI/Window/OverlayMain/StackCategories/StackSystem/StackSystem.hpp"
#include "Request/Request.hpp"
#include "SignalHub.hpp"

extern std::weak_ptr<Builder> BUILDER; // NOLINT(readability-redundant-declaration)
extern std::weak_ptr<App> APP;
extern Window *WINDOW;
extern VideoPlayer *PLAYER;
extern OverlayMain *OVERLAY_MAIN;
extern StackCategories *STACK_CATEGORIES;
extern StackSystem *STACK_SYSTEM;
extern std::weak_ptr<APIClient> API_CLIENT;
extern std::weak_ptr<SignalHub> SIGNAL_HUB; // NOLINT(readability-redundant-declaration)
