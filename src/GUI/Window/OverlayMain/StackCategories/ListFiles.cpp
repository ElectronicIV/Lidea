#include <cstddef>

#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>

#include "Logger.hpp"

#include "ListFiles.hpp"

/**
 * @brief Construct a new LC::ListRow::ListRow object
 *
 */
LC::ListRow::ListRow() {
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

/**
 * @brief init the list of files
 *
 */
void ListFile::init() {
    _store = Gio::ListStore<LC::ListEntry>::create();
    _factory = Gtk::SignalListItemFactory::create();

    // Setup widget creation
    _factory->signal_setup().connect([](const Glib::RefPtr<Gtk::ListItem>& item) {
        LC::ListRow *row = Gtk::make_managed<LC::ListRow>();
        item->set_child(*row);
    });

    // Bind data
    _factory->signal_bind().connect([this](const Glib::RefPtr<Gtk::ListItem>& item) {
        Glib::RefPtr<LC::ListEntry> entry = std::dynamic_pointer_cast<LC::ListEntry>(item->get_item());
        LC::ListRow *row = dynamic_cast<LC::ListRow*>(item->get_child());
        signal_bind_data(entry, row);
    });

    set_model(Gtk::NoSelection::create(_store));
    set_factory(_factory);

    const size_t uri_header_size = sizeof("file://") - 1;
    populate_files(_category.uri.substr(uri_header_size));
}

/**
 * @brief Destroy the List File:: List File object
 *
 */
ListFile::~ListFile() = default;

/**
 * @brief format the file size based on "size"
 *
 * @param file_size file size
 * @return std::string printed file size
 */
static
std::string format_file_size(size_t file_size) {
    constexpr size_t KiB = 1024;
    constexpr size_t MiB = KiB * 1024;
    constexpr size_t GiB = MiB * 1024;

    if (file_size < KiB)
        return std::format("{} B", file_size);
    if (file_size < MiB)
        return std::format("{:.2f} KB", file_size / static_cast<double>(KiB));
    if (file_size < GiB)
        return std::format("{:.2f} MB", file_size / static_cast<double>(MiB));
    return std::format("{:.2f} GB", file_size / static_cast<double>(GiB));
}

/**
 * @brief bind an entry in the list to a row
 *
 * @param entry entry in the list
 * @param row row to be bound
 */
void ListFile::signal_bind_data(const Glib::RefPtr<LC::ListEntry> &entry, LC::ListRow *row) {
    row->signal_clicked().connect(
        [this, entry]() {
            _on_item_activated(entry->get_uri());
        }
    );
    row->title->set_text(entry->get_name());
    row->file_size->set_text(format_file_size(entry->get_file_size()));
}

/**
 * @brief add a file to the list
 *
 * @param path file to be added
 */
void ListFile::populate_files(const std::filesystem::path& path) {
    _store->remove_all();
    if (!std::filesystem::exists(path) || !std::filesystem::is_directory(path)) {
        LOG_ERROR("Invalid path: {}", path.c_str());
        return;
    }
    std::filesystem::directory_iterator dir(path);
    for (const std::filesystem::directory_entry& entry : dir)
        if (entry.is_regular_file())
            _store->append(
                LC::ListEntry::create(
                    entry.path().filename().string(),
                    "file://" + entry.path().string(),
                    std::filesystem::file_size(entry.path())
                )
            );
}
