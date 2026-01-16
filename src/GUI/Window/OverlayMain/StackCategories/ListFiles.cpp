#include <cstddef>

#include <gtkmm/box.h>
#include <gtkmm/image.h>
#include <gtkmm/label.h>
#include <gtkmm/noselection.h>

#include "Logger.hpp"

#include "ListFiles.hpp"

/**
 * @brief format the file size based on "size"
 *
 * @param file_size file size
 * @return std::string printed file size
 */
static std::string
format_file_size(size_t file_size) {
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

namespace LC {

ListRow::ListRow() {
    set_spacing(10);

    viewed_check.set_from_icon_name("checkbox-symbolic");
    append(viewed_check);

    append(title);

    file_size.set_hexpand(true);
    file_size.set_halign(Gtk::Align::END);
    append(file_size);
}

void
ListRow::bind_data(const Glib::RefPtr<LC::ListData> &item) {
    title.set_text(item->get_name());
    file_size.set_text(format_file_size(item->get_file_size()));
}

} // namespace LC

ListFile::ListFile(
    const std::function<void(const std::string &)> &on_item_activated,
    Category category
)
    : _on_item_activated(on_item_activated)
    , _category(std::move(category)) {
    init();
}

ListFile::ListFile(
    BaseObjectType *cobject,
    const Glib::RefPtr<Gtk::Builder> &builder,
    const std::function<void(const std::string &)> &on_item_activated,
    Category category
)
    : A_ListView<LC::ListData, LC::ListRow>(cobject, builder)
    , _on_item_activated(on_item_activated)
    , _category(std::move(category)) {
    init();
}

void
ListFile::init() {
    constexpr size_t uri_header_size = sizeof("file://") - 1;
    populate_files(_category.uri.substr(uri_header_size));
}

void
ListFile::on_activate_item(guint position) {
    auto data = std::dynamic_pointer_cast<LC::ListData>(_store->get_item(position));
    LOG_DEBUG("Activated file ({}) {}: {}", position, data->get_uri(), data->get_name().c_str());
    _on_item_activated(data->get_uri());
}

void
ListFile::populate_files(const std::filesystem::path &path) {
    _path = path;
    sync();
}

void
ListFile::sync() {
    _store->remove_all();
    if (!std::filesystem::exists(_path) || !std::filesystem::is_directory(_path)) {
        LOG_ERROR("Invalid path: {}", _path.c_str());
        return;
    }
    LOG_DEBUG("Populating files from path: {}", _path.c_str());
    std::filesystem::directory_iterator dir(_path);
    for (const std::filesystem::directory_entry &entry : dir)
        if (entry.is_regular_file())
            _store->append(
                LC::ListData::create(
                    entry.path().filename().string(),
                    "file://" + entry.path().string(),
                    std::filesystem::file_size(entry.path())
                )
            );
}
