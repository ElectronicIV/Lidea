#pragma once

#include <memory>

#include <gtkmm/builder.h>

#include "App/App.hpp"
#include "App/Window/Window.hpp"
#include "App/Window/OverlayMain/OverlayMain.hpp"
#include "App/Window/OverlayMain/StackCategories/StackCategories.hpp"

extern Glib::RefPtr<Gtk::Builder> BUILDER;
extern std::unique_ptr<App> APP;
extern Window *WINDOW;
extern std::unique_ptr<VideoPlayer> PLAYER;
extern OverlayMain *OVERLAY_MAIN;
extern StackCategories *STACK_CATEGORIES;
