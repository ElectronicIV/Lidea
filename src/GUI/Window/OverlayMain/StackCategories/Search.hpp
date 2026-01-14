#pragma once

#include <functional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <glibmm/dispatcher.h>
#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/entry.h>
#include <gtkmm/window.h>

#include "Button.hpp"

class Search : public Gtk::Box {
private:
    Glib::RefPtr<Gtk::Entry> entry_search;
    Button *_button_play;
    Button *_button_download;
    Glib::Dispatcher dispatcher;
    std::thread worker;
    std::vector<std::string> output;

    std::function<void(const std::string &)> _play;

public:
    Search(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/,
        std::function<void(const std::string &)> play
    )
        : Gtk::Box(cobject)
        , _play(std::move(play)) {};
    ~Search() = default;

    void
    init();
};
