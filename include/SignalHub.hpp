#pragma once

#include <string>
#include <vector>

#include <glibmm/dispatcher.h>
#include <sigc++/sigc++.h>

#include "DB/Schema.hpp"
#include "Logger.hpp"

// Use Glib::Dispatcher for thread-safe signal emission

class SignalHub {
public:
    using BasicSignal                      = sigc::signal<void()>;
    using MessageSignal                    = sigc::signal<void(std::string)>;
    using DataSignal                       = sigc::signal<void(int)>;
    template <typename T> using ListSignal = sigc::signal<void(std::vector<T>)>;

private:
    BasicSignal _quit;
    BasicSignal _sync_all;
    MessageSignal _sync_one;
    ListSignal<DB::Category> _update_categories;

public:
    SignalHub() {
        _quit.connect_first([]() {
            LOG_INFO("signal_quit emitted");
        });
        _sync_all.connect_first([]() {
            LOG_INFO("signal_sync_all emitted");
        });
        _sync_one.connect_first([](std::string msg) {
            LOG_INFO("signal_sync_one emitted: {}", msg);
        });
        _update_categories.connect_first([](const std::vector<DB::Category> &categories) {
            LOG_INFO("signal_update_categories emitted: {} categories", categories.size());
        });
    }
    ~SignalHub() = default;

    BasicSignal &
    signal_quit() {
        return _quit;
    }
    BasicSignal &
    signal_sync_all() {
        return _sync_all;
    }
    MessageSignal &
    signal_sync_one() {
        return _sync_one;
    }
    ListSignal<DB::Category> &
    signal_update_categories() {
        return _update_categories;
    }
};
