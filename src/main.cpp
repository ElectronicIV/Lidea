#include <gst/gst.h>
#include <iostream>

#include "App/App.hpp"
#include "CRUD/database.hpp"

int main (int argc, char **argv) {
    gst_init (&argc, &argv);

    Glib::RefPtr<App> app = App::create();
    Database db("app.db");
    db.video.InsertVideoFromName("Shrek");
    std::cout << db.video.SelectOneVideo(1).description << "\n";

    int status = app->run(argc, argv);

    gst_deinit();
    return status;
}
