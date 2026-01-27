#include <gst/gst.h>
#include <memory>

#include "DB/database.hpp"

#include "Globals.hpp"
#include "Request/Request.hpp"
#include "Utils.hpp"

std::weak_ptr<SignalHub> SIGNAL_HUB;
std::weak_ptr<App> APP;
std::weak_ptr<APIClient> API_CLIENT;

int
main(int argc, char **argv) {
    std::shared_ptr<APIClient> tmp = utils::make_global<APIClient>(API_CLIENT, APIClient::create());
    if (!tmp)
        return EXIT_FAILURE;
    DB::Database database = DB::Database::create_db();

    std::shared_ptr<SignalHub> signal_hub = utils::make_global<SignalHub>(SIGNAL_HUB);

    std::unique_ptr<void *, void (*)(void *)> gts_guard(nullptr, [](void *) {
        gst_deinit();
    });
    gst_init(&argc, &argv);

    std::shared_ptr<App> app = utils::make_global<App>(APP);
    int status               = app->run(argc, argv);
    // to run the app with an argument, remove the argc,
    // argv from app.run() this leads the argument to be
    // read as a file and will cause the following error:
    // (lidea:196123): GLib-GIO-CRITICAL **: 16:09:52.963:
    // This application can not open files.

    return status;
}
