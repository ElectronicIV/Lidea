#pragma once

#include <memory>
#include <utility>

#include <giomm/menu.h>
#include <giomm/simpleactiongroup.h>
#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/label.h>
#include <gtkmm/overlay.h>
#include <gtkmm/picture.h>
#include <gtkmm/popovermenu.h>
#include <gtkmm/scale.h>
#include <gtkmm/shortcutcontroller.h>
#include <sigc++/connection.h>

#include "PlaybackHandler.hpp"
#include "sigc++/scoped_connection.h"

class VideoPlayer : public Gtk::Overlay {
private:
    // actions
    Glib::RefPtr<Gio::SimpleActionGroup> action_group;
    Glib::RefPtr<Gtk::ShortcutController> controller;
    // connections
    sigc::scoped_connection click_timeout;
    sigc::scoped_connection slider_conn;
    sigc::scoped_connection ui_refresh_conn;
    sigc::scoped_connection timer;
    std::pair<double, double> coord     = { -1, -1 };
    std::pair<double, double> coord_chk = { -1, -1 };
    // Video playback handler
    std::unique_ptr<PlaybackHandler> playback_handler;
    // UI elements
    Glib::RefPtr<Gtk::Picture> videoArea;
    Glib::RefPtr<Gtk::Box> control_bar;
    Glib::RefPtr<Gtk::Scale> slider;
    Glib::RefPtr<Gtk::Label> duration;
    Glib::RefPtr<Gtk::Button> btn_playback;
    Glib::RefPtr<Gio::Menu> menu;
    Gtk::PopoverMenu popover_menu;

    static void
    toggle_fullscreen();
    void
    toggle_playback();

    void
    add_action(
        const std::string &group,
        const std::string &name,
        const std::string &key,
        const std::function<void()> &callback
    );

public:
    VideoPlayer(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/
    );
    ~VideoPlayer();

    void
    play();
    void
    pause();
    void
    stop();
    void
    seek();
    [[nodiscard]]
    bool
    set_uri(const std::string &uri);

    void
    setup_actions();
    bool
    is_playing() const;
    bool
    refresh_ui();
    void
    show_ui();
    void
    set_ui_opacity(double opacity);
    void
    hide_ui();
};
