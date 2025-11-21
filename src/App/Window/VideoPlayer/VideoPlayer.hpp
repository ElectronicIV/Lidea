#pragma once

#include "glibmm/refptr.h"
#include "gtkmm/label.h"
#include "sigc++/connection.h"
#include <memory>
#include <utility>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/application.h>
#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/popovermenu.h>
#include <gtkmm/picture.h>
#include <gtkmm/scale.h>
#include <gtkmm/window.h>
#pragma GCC diagnostic pop

#include "PlaybackHandler.hpp"

class VideoPlayer {
private:
    sigc::connection slider_conn;
    sigc::connection ui_refresh_conn;
    sigc::connection timer;
    std::pair<double, double> coord = {-1, -1};
    std::pair<double, double> coord_chk = {-1, -1};

    Glib::RefPtr<Gtk::Builder> _builder;
    Gtk::Application *_app;
    Gtk::Window *_window;
    std::unique_ptr<PlaybackHandler> playback_handler;
    Glib::RefPtr<Gtk::Picture> videoArea;
    Glib::RefPtr<Gtk::Box> control_bar;
    Glib::RefPtr<Gtk::Scale> slider;
    Glib::RefPtr<Gtk::Label> duration;
    Glib::RefPtr<Gtk::Button> btn_playback;
    Glib::RefPtr<Gio::Menu> menu;
    Gtk::PopoverMenu popover_menu;

    void toggle_fullscreen();
    void toggle_playback();
public:
    VideoPlayer(Glib::RefPtr<Gtk::Builder> builder, Gtk::Application *app, Gtk::Window *window);
    ~VideoPlayer();

    void play();
    void pause();
    void stop();
    void seek();
    [[nodiscard]]
    bool set_uri(const std::string& uri);

    void setup_actions();
    bool is_playing() const;
    bool refresh_ui();
    void show_ui();
    void set_ui_opacity(double opacity);
    void hide_ui();
};
