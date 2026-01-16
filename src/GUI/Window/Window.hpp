#pragma once

#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>

class Window : public Gtk::ApplicationWindow {
private:
    bool
    on_close_request() override;

    void
    setup_video_player_actions();

public:
    Window(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/
    )
        : Gtk::ApplicationWindow(cobject) {}
    ~Window() = default;

    void
    init();
};
