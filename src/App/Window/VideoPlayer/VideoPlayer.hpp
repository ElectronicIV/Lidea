#pragma once

#include <memory>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/builder.h>
#include "gtkmm/button.h"
#include <gtkmm/picture.h>
#include <gtkmm/scale.h>
#pragma GCC diagnostic pop

#include "PlaybackHandler.hpp"

class VideoPlayer {
private:
    sigc::connection slider_conn;
    sigc::connection ui_refresh_conn;

    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Application *_app;
    std::unique_ptr<PlaybackHandler> playback_handler;
    Glib::RefPtr<Gtk::Picture> videoArea;
    Glib::RefPtr<Gtk::Scale> slider;
    Glib::RefPtr<Gtk::Button> toggle_playback;

public:
    VideoPlayer(Glib::RefPtr<Gtk::Builder> builder, Gtk::Application *app);
    ~VideoPlayer();

    void play();
    void pause();
    void stop();
    void seek();

    void setup_actions();
    bool is_playing() const;
    bool refresh_ui();
};
