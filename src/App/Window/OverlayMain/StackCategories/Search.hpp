# pragma once

#include <functional>
#include <string>
#include <thread>
#include <vector>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/window.h>
#pragma GCC diagnostic pop
#include <glibmm/dispatcher.h>

class Search : public Gtk::Box {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
    Glib::RefPtr<Gtk::Entry> entry_search;
    Glib::RefPtr<Gtk::Button> button_play;
    Glib::RefPtr<Gtk::Button> button_download;
    Gtk::Window *_window;
    Glib::Dispatcher dispatcher;
    std::thread worker;
    std::vector<std::string> output;

    std::function<void(const std::string&)> _play;
public:
    Search(BaseObjectType* cobject,
        const Glib::RefPtr<Gtk::Builder>& builder,
        Gtk::Window *window,
        std::function<void(const std::string&)> play) :
            Gtk::Box(cobject),
            _builder(builder),
            _window(window),
            _play(play) {};
    ~Search() = default;

    void init();
};
