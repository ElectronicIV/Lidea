#pragma once

#include <string>
#include <vector>

#include <glibmm/dispatcher.h>
#include <sigc++/sigc++.h>

#include "DB/Schema.hpp"

// Use Glib::Dispatcher for thread-safe signal emission

class SignalHub {
public:
    using BasicSignal = sigc::signal<void()>;
    using MessageSignal = sigc::signal<void(std::string)>;
    using DataSignal = sigc::signal<void(int)>;
    template<typename T>
    using ListSignal = sigc::signal<void(std::vector<T>)>;
private:
    BasicSignal _quit;
    BasicSignal _sync_all;
    MessageSignal _sync_one;
    ListSignal<Category> _update_categories;
public:
    SignalHub() = default;
    ~SignalHub() = default;

    BasicSignal& signal_quit() { return _quit; }
    BasicSignal& signal_sync_all() { return _sync_all; }
    MessageSignal& signal_sync_one() { return _sync_one; }
    ListSignal<Category>& signal_update_categories() { return _update_categories; }
};
