#pragma once

#include <memory>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#pragma GCC diagnostic pop

#include "Window/Window.hpp"

class App : public Gtk::Application {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    std::unique_ptr<Window> _window;
    App() : Gtk::Application("eu.epitech.lidea") {}

    void on_activate() override;
public:
    static Glib::RefPtr<App> create() {
        return Glib::RefPtr<App>(new App());
    }
};
