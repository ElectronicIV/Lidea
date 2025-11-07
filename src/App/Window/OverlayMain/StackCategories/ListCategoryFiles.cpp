#include <cstddef>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>
#pragma GCC diagnostic pop

#include "ListCategoryFiles.hpp"
#include "Logger.hpp"

LC::ListRow::ListRow() : Gtk::Button() {
    box = Gtk::make_managed<Gtk::Box>(Gtk::Orientation::HORIZONTAL, 10);
    set_child(*box);

    viewed_check = Gtk::make_managed<Gtk::Image>();
    viewed_check->set_from_icon_name("checkbox-symbolic");
    box->append(*viewed_check);

    title = Gtk::make_managed<Gtk::Label>();
    box->append(*title);

    file_size = Gtk::make_managed<Gtk::Label>();
    file_size->set_hexpand(true);
    file_size->set_halign(Gtk::Align::END);
    box->append(*file_size);
}

void ListCategoryFile::init() {
    _store = Gio::ListStore<LC::ListEntry>::create();
    g_assert(_store);
    _factory = Gtk::SignalListItemFactory::create();
    g_assert(_factory);

    // Setup widget creation
    _factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem>& item) {
        LC::ListRow *row = Gtk::make_managed<LC::ListRow>();
        item->set_child(*row);
    });

    // Bind data
    _factory->signal_bind().connect([this](const Glib::RefPtr<Gtk::ListItem>& item) {
        Glib::RefPtr<LC::ListEntry> entry = std::dynamic_pointer_cast<LC::ListEntry>(item->get_item());
        g_assert(entry);
        LC::ListRow *row = dynamic_cast<LC::ListRow*>(item->get_child());
        g_assert(row);
        signal_bind_data(entry, row);
    });

    set_model(Gtk::NoSelection::create(_store));
    set_factory(_factory);

    const size_t uri_header_size = sizeof("file://") - 1;
    populate_files(_category.uri.substr(uri_header_size));
}

ListCategoryFile::~ListCategoryFile() = default;

static
std::string format_file_size(size_t file_size) {
    constexpr size_t KB = 1024;
    constexpr size_t MB = KB * 1024;
    constexpr size_t GB = MB * 1024;

    if (file_size < KB)
        return std::format("{} B", file_size);
    else if (file_size < MB)
        return std::format("{:.2f} KB", file_size / static_cast<double>(KB));
    else if (file_size < GB)
        return std::format("{:.2f} MB", file_size / static_cast<double>(MB));
    else
        return std::format("{:.2f} GB", file_size / static_cast<double>(GB));
}

void ListCategoryFile::signal_bind_data(const Glib::RefPtr<LC::ListEntry> &entry, LC::ListRow *row) {
    row->signal_clicked().connect(
        [this, entry]() {
            _on_item_activated(entry->get_uri());
        }
    );
    row->title->set_text(entry->get_name());
    row->file_size->set_text(format_file_size(entry->get_file_size()));
}

void ListCategoryFile::populate_files(const std::filesystem::path& path) {
    _store->remove_all();
    if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) {
        LOG_PERROR("Invalid path: {}", path.c_str());
        return;
    }
    std::filesystem::directory_iterator dir(path);
    for (const std::filesystem::directory_entry& f : dir)
        if (f.is_regular_file())
            _store->append(
                LC::ListEntry::create(
                    f.path().filename().string(),
                    "file://" + f.path().string(),
                    std::filesystem::file_size(f.path())
                )
            );
}
