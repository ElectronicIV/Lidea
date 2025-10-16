#include <memory>
#include <string>

#pragma GCC diagnostic push
#pragma once

#include "database.hpp"

using namespace sqlite_orm;

std::shared_ptr<decltype(initStorage(""))> createDB(std::string file) {
    std::shared_ptr<decltype(initStorage(file))> db;
    db->sync_schema();
    return db;
}