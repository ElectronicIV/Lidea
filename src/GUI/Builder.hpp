#pragma once

#include <gtkmm/builder.h>
#include "Logger.hpp"

extern std::weak_ptr<class Builder> BUILDER;

class Builder {
private:
    Glib::RefPtr<Gtk::Builder> _builder;
public:
    Builder(const std::string& filepath) {
        _builder = Gtk::Builder::create_from_file(filepath);
    }
    ~Builder() = default;

    template<typename T>
    static
    Glib::RefPtr<T> get_object(const std::string& name) {
        std::shared_ptr<Builder> builder = BUILDER.lock();
        if (!builder) {
            LOG_ERROR("Builder instance is expired");
            std::abort();
        }
        Glib::RefPtr<T> tmp = builder->_builder->get_object<T>(name);
        if (!tmp) {
            LOG_ERROR("Failed to get object '{}'", name);
            std::abort();
        }
        return tmp;
    }

    template<typename T, typename... Args>
    static
    T *get_derived(const std::string& name, Args&&... args) {
        std::shared_ptr<Builder> builder = BUILDER.lock();
        if (!builder) {
            LOG_ERROR("Builder instance is expired");
            std::abort();
        }
        T *tmp = builder->_builder->get_widget_derived<T>(builder->_builder, name, std::forward<Args>(args)...);
        if (!tmp) {
            LOG_ERROR("Failed to get derived widget '{}'", name);
            std::abort();
        }
        return tmp;
    }
};
