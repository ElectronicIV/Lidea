#pragma once

#include <gtkmm/application.h>
#include <gtkmm/builder.h>

class App : public Gtk::Application {
private:
    void on_activate() override;
public:
    App() : Gtk::Application("eu.epitech.lidea") {}
    ~App() = default;
};
