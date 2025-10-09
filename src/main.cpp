#include <gst/gst.h>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wundef"
#pragma GCC diagnostic ignored "-Wunused-local-typedefs"
#include "sqlite_orm/include/sqlite_orm/sqlite_orm.h"
#pragma GCC diagnostic pop

#include "App.hpp"

using namespace sqlite_orm;

// Define model classes
struct User {
    int id;
    std::string name;
    int age;
};

struct Post {
    int id;
    int userId;
    std::string title;
    std::string content;
};

// Define the schema and ORM storage
inline auto initStorage(const std::string &path) {
    return make_storage(path,
        make_table("users",
            make_column("id", &User::id, primary_key().autoincrement()),
            make_column("name", &User::name),
            make_column("age", &User::age)
        )
    );
}

int main (int argc, char **argv) {
    gst_init (&argc, &argv);

    Glib::RefPtr<App> app = App::create();

    int status = app->run(argc, argv);

    gst_deinit();
    return status;
}
