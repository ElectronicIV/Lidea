#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/applicationwindow.h>
#include <gtkmm/button.h>
#include <gtkmm/stack.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/settings.h>
#pragma GCC diagnostic pop

#include "Logger.hpp"

#include "global.hpp"

Glib::RefPtr<Gtk::Builder> BUILDER;
Window *WINDOW;

void App::on_activate() {
    Glib::RefPtr<Gtk::Settings> settings = Gtk::Settings::get_default();
    settings->property_gtk_theme_name() = "Adwaita";
    settings->property_gtk_application_prefer_dark_theme() = true;

    BUILDER = Gtk::Builder::create_from_file("layout/builder.ui");

    Glib::RefPtr<Gtk::CssProvider> css_provider = Gtk::CssProvider::create();
    LOG_ASSERT(css_provider);
    css_provider->load_from_path("layout/style.css");
    Gtk::StyleContext::add_provider_for_display(
        Gdk::Display::get_default(),
        css_provider,
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    WINDOW = BUILDER->get_widget_derived<Window>(BUILDER, "window_main");
    add_window(*WINDOW);

    WINDOW->init();
}
