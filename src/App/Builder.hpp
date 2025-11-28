#pragma once

#include <gtkmm/builder.h>

#include "Logger.hpp"

class Builder {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
public:
    Builder(const std::string& filepath) {
        _builder = Gtk::Builder::create_from_file(filepath);
    }
    ~Builder() = default;

    template<typename T>
    Glib::RefPtr<T> get_object(const std::string& name) {
        Glib::RefPtr<T> tmp = _builder->get_object<T>(name);
        if (!tmp) {
            LOG_ERROR("Failed to get object '{}'", name);
            std::abort();
        }
        return tmp;
    }

    template<typename T, typename... Args>
    T* get_derived(const std::string& name, Args&&... args) {
        T* tmp = _builder->get_widget_derived<T>(_builder, name, std::forward<Args>(args)...);
        if (!tmp) {
            LOG_ERROR("Failed to get derived widget '{}'", name);
            std::abort();
        }
        return tmp;
    }
};
