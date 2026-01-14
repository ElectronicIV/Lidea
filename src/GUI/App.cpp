#include <gtkmm/cssprovider.h>
#include <gtkmm/settings.h>

#include "Globals.hpp"
#include "Utils.hpp"

std::weak_ptr<Builder> BUILDER;
Window *WINDOW;

/**
 * @brief get all the elements from the builder
 *
 */
void
App::on_activate() {
    Glib::RefPtr<Gtk::Settings> settings                   = Gtk::Settings::get_default();
    settings->property_gtk_theme_name()                    = "Adwaita";
    settings->property_gtk_application_prefer_dark_theme() = true;

    _builder = utils::make_global<Builder>(BUILDER, "layout/builder.ui");

    Glib::RefPtr<Gtk::CssProvider> css_provider = Gtk::CssProvider::create();
    css_provider->load_from_path("layout/style.css");
    Gtk::StyleContext::add_provider_for_display(
        Gdk::Display::get_default(),
        css_provider,
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    WINDOW = Builder::get_derived<Window>("window_main");
    add_window(*WINDOW);

    WINDOW->init();
}
