#pragma once

#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <sigc++/sigc++.h>

class Button : public Gtk::Button {
public:
    Button(
        Gtk::Button::BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/,
        const sigc::slot<void()> &handler
    )
        : Gtk::Button(cobject) {
        signal_clicked().connect(handler);
    }
    ~Button() = default;
};
