#pragma once

#include <sigc++/sigc++.h>

class Lidea {
private:
    void
    on_sync_all();
    void
    on_sync_one(const std::string &item);
    sigc::scoped_connection _sync_all_connection;
    sigc::scoped_connection _sync_one_connection;

public:
    Lidea();
    ~Lidea() = default;
};
