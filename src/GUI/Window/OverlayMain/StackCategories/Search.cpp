#include <format>
#include <thread>

#include <gtkmm/alertdialog.h>
#include <gdkmm/cursor.h>

#include "Globals.hpp"

#include "Search.hpp"

/**
 * @brief init the search bar
 *
 */
void Search::init() {
    entry_search = Builder::get_object<Gtk::Entry>("entry_search");

    _button_play = Builder::get_derived<Button>(
        "button_search_play",
        [this]() {
            _play(entry_search->get_text());
        }
    );

    _button_download = Builder::get_derived<Button>(
        "button_search_download",
        [this]() {
            Glib::RefPtr<Gdk::Cursor> cursor = Gdk::Cursor::create("wait");
            WINDOW->set_cursor(cursor);

            worker = std::thread([this]() {
                std::string cmd = std::format("yt-dlp '{}'", entry_search->get_text().c_str());
                std::array<char, 4096> buffer{};

                std::unique_ptr<FILE, int (*)(FILE *)> pipe(popen(cmd.c_str(), "r"), pclose);
                if (!pipe)
                    return;

                while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
                    output.emplace_back(buffer.data());

                dispatcher.emit();
            });
            worker.detach();
        }
    );

    dispatcher.connect([this]() {
        WINDOW->set_cursor();
        std::string log_output = std::format(
            "Download finished:\n"
            "{}",
            output.back()
        );
        Glib::RefPtr<Gtk::AlertDialog> dialog = Gtk::AlertDialog::create(log_output);
        dialog->set_buttons({"OK"});
        dialog->choose([](const Glib::RefPtr<Gio::AsyncResult>&) {});
    });
}
