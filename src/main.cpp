#include <gst/gst.h>

#include "App.hpp"

int main (int argc, char **argv) {
    db_call();
    gst_init (&argc, &argv);

    Glib::RefPtr<App> app = App::create();

    int status = app->run(argc, argv);

    gst_deinit();
    return status;
}
