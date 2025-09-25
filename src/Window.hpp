#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/window.h>
#pragma GCC diagnostic pop
#include <gtkmm/button.h>


class Window : public Gtk::Window
{
public:
    Window();
    ~Window() = default;

protected:
    //Signal handlers:
    void on_button_clicked();

    //Member widgets:
    Gtk::Button m_button;
};
