#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

#include "VideoPlayer/VideoPlayer.hpp"

class Window : public Gtk::ApplicationWindow {
private:
    std::shared_ptr<VideoPlayer> player;

    bool on_close_request() override;

    void setup_video_player_actions();
public:
    Window(BaseObjectType* cobject, const Glib::RefPtr<Gtk::Builder>& /*builder*/):
        Gtk::ApplicationWindow(cobject) {}
    ~Window() = default;

    void init();
};
