#include <gst/gst.h>

#include "DB/database.hpp"

#include "Globals.hpp"

std::unique_ptr<App> APP;

int main (int argc, char **argv) {
    std::string home_path = std::getenv("HOME");
    Database db("app.db");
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

    gst_init(&argc, &argv);

    APP = std::make_unique<App>();
    int status = APP->run(argc, argv);
    // to run the app with an argument, remove the argc, argv from app.run()
    // this leads the argument to be read as a file and will cause the following error:
    // (lidea:196123): GLib-GIO-CRITICAL **: 16:09:52.963: This application can not open files.

    gst_deinit();
    return status;
}
