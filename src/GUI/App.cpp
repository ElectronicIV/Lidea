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

    const std::string data_dir = "/usr/share/lidea"; // <- assets live here

    // Load builder
    _builder = utils::make_global<Builder>(BUILDER, data_dir + "/builder.ui");
    if (!_builder) {
        LOG_ERROR("Failed to load builder.ui from {}", data_dir + "/builder.ui");
        return;
    }

    // Load CSS
    Glib::RefPtr<Gtk::CssProvider> css_provider = Gtk::CssProvider::create();
    css_provider->load_from_path(data_dir + "/style.css");
    Gtk::StyleContext::add_provider_for_display(
        Gdk::Display::get_default(),
        css_provider,
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    // Main window
    WINDOW = Builder::get_derived<Window>("window_main");

    if (WINDOW == nullptr) {
        LOG_ERROR("window_main not found in builder.ui");
        return;
    }
    add_window(*WINDOW);
    WINDOW->init();
}
