#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

class App : public Gtk::Application {
private:
    void on_activate() override;
public:
    App() : Gtk::Application("eu.epitech.lidea") {}
    ~App() = default;
};
