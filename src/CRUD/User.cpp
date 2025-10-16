#include <memory>
#include <string>

#pragma GCC diagnostic push
#pragma once

#include "User.hpp"

using namespace sqlite_orm;

DbUser::DbUser(std::string file,
    std::shared_ptr<decltype(initStorage(file))> storage) {
    db = storage;
    filename = file;
}

void DbUser::InsertUser(User newUser) {
    db->insert<User>(newUser);
}

void DbUser::DeleteUser(User user) {
    db->remove<User>(user.id);
}

std::vector<User> DbUser::SelectAllUsers() {
    return db->get_all<User>();
}

User DbUser::SelectOneUser(int userId) {
    return db->get<User>(userId);
}

void DbUser::UpdateUser(User &user) {
    db->update(user);
}