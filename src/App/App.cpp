#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/stack.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/settings.h>
#pragma GCC diagnostic pop

#include "Logger.hpp"

#include "App.hpp"
#include "Window/Window.hpp"

void App::on_activate() {
    auto settings = Gtk::Settings::get_default();
    settings->property_gtk_theme_name() = "Adwaita";
    settings->property_gtk_application_prefer_dark_theme() = true;

    _builder = Gtk::Builder::create_from_file("layout/builder.ui");

    Glib::RefPtr<Gtk::CssProvider> css_provider = Gtk::CssProvider::create();
    LOG_ASSERT(css_provider);
    css_provider->load_from_path("layout/style.css");
    Gtk::StyleContext::add_provider_for_display(
        Gdk::Display::get_default(),
        css_provider,
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    Window *_window = _builder->get_widget_derived<Window>(_builder, "window_main", this);
    LOG_ASSERT(_window);
    add_window(*_window);

    _window->init();
}
