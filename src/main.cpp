#include <gst/gst.h>
#include <memory>

#include "DB/database.hpp"

#include "Globals.hpp"
#include "Request/Request.hpp"

std::unique_ptr<App> APP;
std::unique_ptr<APIClient> API_CLIENT;

int main (int argc, char **argv) {
    API_CLIENT = std::make_unique<APIClient>();
    Database database = create_db();

    gst_init(&argc, &argv);

    APP = std::make_unique<App>();
    int status = APP->run(argc, argv);
    // to run the app with an argument, remove the argc, argv from app.run()
    // this leads the argument to be read as a file and will cause the following error:
    // (lidea:196123): GLib-GIO-CRITICAL **: 16:09:52.963: This application can not open files.

    gst_deinit();
    API_CLIENT.reset();
    return status;
}
