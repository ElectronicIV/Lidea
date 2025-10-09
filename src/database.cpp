#include <cstddef>
#include <iostream>
#include <string>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wundef"
#pragma GCC diagnostic ignored "-Wunused-local-typedefs"
#include "sqlite_orm/sqlite_orm.h"
#pragma GCC diagnostic pop

using namespace sqlite_orm;

// Define model classes
struct User {
    std::string name;
    std::string pwd;
    std::string langue;
    int id;
};

struct Video {
    int id;
    std::string name;
    std::string user;
    std::string langue;
    std::string description;
    std::string path;
    std::string genre;
};

// Define the schema and ORM storage
auto initStorage(const std::string &path) {
    return make_storage(path,
        make_table("users",
            make_column("name", &User::name),
            make_column("password", &User::pwd),
            make_column("langue", &User::langue),
            make_column("id", &User::id, primary_key())
        ),
        make_table("video",
            make_column("id", &Video::id, primary_key()),
            make_column("name", &Video::name),
            make_column("user", &Video::user),
            make_column("langue", &Video::langue),
            make_column("description", &Video::description),
            make_column("path", &Video::path),
            make_column("genrer", &Video::genre)
)
    );
}

int db_call() {
    // Create or open database
    auto storage = initStorage("db.sqlite");
    storage.sync_schema();  // create tables if not exist

    // Create users
    User antoine{"Antoine", "bonjour", "francais", 0};
    User lilian{"Lilian", "Aner_Yg", "anglais", 1};
    // Insert into DB
    storage.insert(antoine);
    storage.insert(lilian);

    // Create posts
    storage.insert(Video{
        0,
        "ping issue",
        antoine.name,
        "francais",
        "Math pres of ping issues",
        "file:///home/lilianbazantay/Videos/Webcam/2023-12-08-100358.webm",
        "education"});
    
    auto store = storage.get_all<User>();
    for (size_t i = 0; i < store.size(); i++) {
        std::cout << store[i].name << ": " << store[i].pwd << " (" << store[i].langue << ")\n";
        std::cout <<i<<"\n";
    }

    // Query: join users and posts
    auto joined = storage.select(columns(&User::name, &Video::name),
                                 inner_join<Video>(on(c(&User::name) == &Video::user)));

    std::cout << "\nUser vids:\n";
    for (auto &[userName, vidName] : joined) {
        std::cout << userName << " -> " << vidName << "\n";
    }

    // Update
    antoine.langue = "german";
    storage.update(antoine);

    // Delete
    storage.remove<Video>(0);
    std::cout << "finish\n";

    return 0;
}