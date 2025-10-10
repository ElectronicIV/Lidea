#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/stack.h>
#pragma GCC diagnostic pop

#include "App.hpp"
#include "Window/Window.hpp"

void App::on_activate() {
    _builder = Gtk::Builder::create_from_file("layout/builder.ui");

    // Main window setup
    _window = std::make_unique<Window>(this, _builder);
    add_window(*_window->self());

    _window->run();
}
