#include <gst/gst.h>
#include <iostream>
#include <optional>
#include <thread>

#include "App/App.hpp"
#include "DB/Schema.hpp"
#include "DB/database.hpp"
#include "global.hpp"

std::optional<std::string> s = std::nullopt;

int main (int argc, char **argv) {
    std::string home_path = std::getenv("HOME");
    Database db("app.db");
    std::jthread test([&](){
        auto j = db.video.InsertVideoFromName("Shrek");
        auto i = db.audio.InsertAudio("Castle of Glass");
        if (j.has_value())
            std::cout << db.video.SelectOneVideo(j.value()).description << "\n";
        if (i.has_value())
            std::cout << db.audio.SelectOneAudio(i.value()).description << "\n";
    });
    if (!DB->count<Category>()) {
        Category cat = Category{
            0,
            "Movies",
            "video-x-generic",
            true,
            "file://" + home_path + "/Videos"
        };
        DB->insert<Category>(cat);
    }

    if (argc == 2)
        s = argv[1];
    else
        s = std::nullopt;
    gst_init(&argc, &argv);

    Glib::RefPtr<App> app = App::create();
    int status = app->run(argc, argv);
    // to run the app with an argument, remove the argc, argv from app->run()
    // this leads the argument to be read as a file and will cause the following error:
    // (lidea:196123): GLib-GIO-CRITICAL **: 16:09:52.963: This application can not open files.

    gst_deinit();
    return status;
}
