#include "global.hpp"
#include <format>
#include <thread>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wredundant-decls"
#include <gtkmm/alertdialog.h>
#include <gdkmm/cursor.h>
#pragma GCC diagnostic pop

#include "global.hpp"
#include "Logger.hpp"

#include "Search.hpp"

void Search::init() {
    entry_search = BUILDER->get_object<Gtk::Entry>("entry_search");
    LOG_ASSERT(entry_search);

    button_play = BUILDER->get_object<Gtk::Button>("button_search_play");
    LOG_ASSERT(button_play);
    button_play->signal_clicked().connect(
        [this]() {
            _play(entry_search->get_text());
        }
    );

    button_download = BUILDER->get_object<Gtk::Button>("button_search_download");
    LOG_ASSERT(button_download);
    button_download->signal_clicked().connect([this]() {
        Glib::RefPtr<Gdk::Cursor> cursor = Gdk::Cursor::create("wait");
        WINDOW->set_cursor(cursor);

        worker = std::thread([this]() {
            std::string cmd =
                std::format("yt-dlp '{}'", entry_search->get_text().c_str());
            std::array<char, 4096> buffer{};

            std::unique_ptr<FILE, int (*)(FILE *)> pipe(popen(cmd.c_str(), "r"), pclose);
            if (!pipe)
                return;

            while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
                output.emplace_back(buffer.data());

            dispatcher.emit();
        });
        worker.detach();
    });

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
