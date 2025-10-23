#pragma once

#include <cstddef>
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/builder.h>
#include <gtkmm/listview.h>
#include <giomm/liststore.h>
#include <gtkmm/signallistitemfactory.h>
#pragma GCC diagnostic pop

#include <filesystem>

class ListEntry : public Glib::Object {
private:
    Glib::ustring _name;
    std::string _uri;
    size_t _file_size;
public:
    ListEntry(const Glib::ustring& name, const std::string& uri, size_t file_size = 0):
        _name(name),
        _uri(uri),
        _file_size(file_size) {}

    static Glib::RefPtr<ListEntry> create(const Glib::ustring& name, const std::string& file_path, size_t file_size = 0) {
        return Glib::make_refptr_for_instance<ListEntry>(new ListEntry(name, file_path, file_size));
    }

    Glib::ustring get_name() const {
        return _name;
    }
    std::string get_uri() const {
        return _uri;
    }
    size_t get_file_size() const {
        return _file_size;
    }
};

class ListCategory {
private:
    Glib::RefPtr<Gtk::ListView> _list_view;
    Glib::RefPtr<Gio::ListStore<ListEntry>> _store;
    Glib::RefPtr<Gtk::SignalListItemFactory> _factory;
    std::function<void(const std::string&)> _on_item_activated;
public:
    ListCategory(
        const Glib::RefPtr<Gtk::Builder>& builder,
        std::string category_name,
        std::function<void(const std::string&)> on_item_activated);
    ~ListCategory();

    void populate_files(const std::filesystem::path& path);
};

