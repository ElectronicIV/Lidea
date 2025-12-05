#pragma once

#include <cstddef>
#include <filesystem>
#include <utility>

#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/listview.h>
#include <giomm/liststore.h>
#include <gtkmm/signallistitemfactory.h>

#include "DB/Schema.hpp"

// LIST_CATEGORIES
namespace LC {

    class ListEntry : public Glib::Object {
    private:
        Glib::ustring _name;
        std::string _uri;
        size_t _file_size;
    public:
        ListEntry(Glib::ustring  name, std::string  uri, size_t file_size = 0):
            _name(std::move(name)),
            _uri(std::move(uri)),
            _file_size(file_size) {}

        static Glib::RefPtr<ListEntry> create(const Glib::ustring& name, const std::string& file_path, size_t file_size = 0) {
            return Glib::make_refptr_for_instance<ListEntry>(new ListEntry(name, file_path, file_size));
        }

        Glib::ustring get_name() const { return _name; }
        std::string get_uri() const { return _uri; }
        size_t get_file_size() const { return _file_size; }
    };

    class ListRow : public Gtk::Button {
    public:
        Gtk::Box *box;
        Gtk::Image *viewed_check;
        Gtk::Label *title;
        Gtk::Label *file_size;

        ListRow();
    };

}

class ListFile : public Gtk::ListView {
private:
    Glib::RefPtr<Gio::ListStore<LC::ListEntry>> _store;
    Glib::RefPtr<Gtk::SignalListItemFactory> _factory;
    std::function<void(const std::string&)> _on_item_activated;
    Category _category;

    void signal_bind_data(const Glib::RefPtr<LC::ListEntry> &entry, LC::ListRow *row);
public:
    ListFile(
        const std::function<void(const std::string&)> &on_item_activated,
        Category category) :
        _on_item_activated(on_item_activated),
        _category(std::move(category)) {}
    ListFile(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder>& /*builder*/,
        const std::function<void(const std::string&)> &on_item_activated,
        Category category) :
        Gtk::ListView(cobject),
        _on_item_activated(on_item_activated),
        _category(std::move(category)) {}
    ~ListFile();

    void init();
    void populate_files(const std::filesystem::path& path);
};

