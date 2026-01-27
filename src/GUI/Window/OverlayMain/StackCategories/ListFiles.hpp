#pragma once

#include <cstddef>
#include <filesystem>
#include <functional>
#include <utility>

#include <giomm/liststore.h>
#include <gtkmm/box.h>
#include <gtkmm/builder.h>
#include <gtkmm/button.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/listview.h>
#include <gtkmm/signallistitemfactory.h>

#include "A_ListView.hpp"
#include "DB/Schema.hpp"

// LIST_CATEGORIES
namespace LC {

class ListData : public A_ListData {
private:
    Glib::ustring _name;
    std::string _uri;
    size_t _file_size;

public:
    ListData(Glib::ustring name, std::string uri, size_t file_size = 0)
        : _name(std::move(name))
        , _uri(std::move(uri))
        , _file_size(file_size) {}

    static Glib::RefPtr<ListData>
    create(const Glib::ustring &name, const std::string &file_path, size_t file_size = 0) {
        return Glib::make_refptr_for_instance<ListData>(new ListData(name, file_path, file_size));
    }

    Glib::ustring
    get_name() const {
        return _name;
    }
    std::string
    get_uri() const {
        return _uri;
    }
    size_t
    get_file_size() const {
        return _file_size;
    }
};

class ListRow : public A_ListRow<ListData> {
public:
    Gtk::Image viewed_check;
    Gtk::Label title;
    Gtk::Label file_size;

    ListRow();

    void
    bind_data(const Glib::RefPtr<ListData> &item) override;
};

} // namespace LC

class ListFile : public A_ListView<LC::ListData, LC::ListRow> {
private:
    std::function<void(const std::string &)> _on_item_activated;
    DB::Category _category;
    std::filesystem::path _path;

    void
    init();

public:
    ListFile(
        const std::function<void(const std::string &)> &on_item_activated,
        DB::Category category
    );
    ListFile(
        BaseObjectType *cobject,
        const Glib::RefPtr<Gtk::Builder> & /*builder*/,
        const std::function<void(const std::string &)> &on_item_activated,
        DB::Category category
    );
    ~ListFile() = default;

    void
    sync() override;

    void
    on_select_item(guint position) override {
        LOG_DEBUG("Selected file at position {}", position);
    }

    void
    on_activate_item(guint position) override;

    void
    populate_files(const std::filesystem::path &path);
};
