#include <gst/gst.h>

#include "App/App.hpp"
#include "src/CRUD/database.hpp"

int main (int argc, char **argv) {
    gst_init (&argc, &argv);

    Glib::RefPtr<App> app = App::create();
    Database db("app.db");

    int status = app->run(argc, argv);

    gst_deinit();
    return status;
}
