#pragma once

#include <gtkmm/application.h>
#include <gtkmm/builder.h>
#include <memory>

#include "Builder.hpp"

class App : public Gtk::Application {
private:
    std::shared_ptr<Builder> _builder;

    void
    on_activate() override;

public:
    App()
        : Gtk::Application("eu.epitech.lidea") {}
    ~App() = default;
};
