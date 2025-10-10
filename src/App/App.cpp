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

    Window *_window = _builder->get_widget_derived<Window>(_builder, "window_main", this);
    g_assert(_window);
    add_window(*_window);

    _window->init();
}
