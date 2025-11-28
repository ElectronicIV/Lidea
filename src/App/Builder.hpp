#pragma once

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#pragma GCC diagnostic pop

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
        Glib::RefPtr<T> a = _builder->get_object<T>(name);
        if (!a) {
            LOG_ERROR("Failed to get object '{}'", name);
            std::abort();
        }
        return a;
    }

    template<typename T, typename... Args>
    T* get_derived(const std::string& name, Args&&... args) {
        T* a = _builder->get_widget_derived<T>(_builder, name, std::forward<Args>(args)...);
        if (!a) {
            LOG_ERROR("Failed to get derived widget '{}'", name);
            std::abort();
        }
        return a;
    }
};
