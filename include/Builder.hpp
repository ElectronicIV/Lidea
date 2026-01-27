#pragma once

#include "Logger.hpp"
#include <cstdlib>
#include <gtkmm/builder.h>

extern std::weak_ptr<class Builder> BUILDER;

class Builder {
private:
    Glib::RefPtr<Gtk::Builder> _builder;

public:
    Builder(const std::string &filepath) { _builder = Gtk::Builder::create_from_file(filepath); }
    ~Builder() = default;

    /**
     * @brief Get a gtkmm object from the builder
     *
     * @tparam T type of the object
     * @param name name of the object
     * @return Glib::RefPtr<T> reference to the objects
     */
    template <typename T>
    static Glib::RefPtr<T>
    get_object(const std::string &name) {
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

    /**
     * @brief Get the derived object
     *
     * @tparam T type of the object
     * @tparam Args list of argument
     * @param name name of the object
     * @param args list of every object to get
     * @return T* all the derived object
     */
    template <typename T, typename... Args>
    static T *
    get_derived(const std::string &name, Args &&...args) {
        std::shared_ptr<Builder> builder = BUILDER.lock();
        if (!builder) {
            LOG_ERROR("Builder instance is expired");
            std::exit(1);
        }
        T *tmp = builder->_builder
                     ->get_widget_derived<T>(builder->_builder, name, std::forward<Args>(args)...);
        if (!tmp) {
            LOG_ERROR("Failed to get derived widget '{}'", name);
            std::exit(1);
        }
        return tmp;
    }
};
