#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#pragma GCC diagnostic pop

class App : public Gtk::Application {
protected:
    App() : Gtk::Application("eu.epitech.lidea") {}

    void on_activate() override;
public:
    static Glib::RefPtr<App> create() {
        return Glib::RefPtr<App>(new App());
    }
};
