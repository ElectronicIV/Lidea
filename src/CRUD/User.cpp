#include <memory>
#include <string>

#pragma GCC diagnostic push

#include "User.hpp"

using namespace sqlite_orm;

DbUser::DbUser(
    std::shared_ptr<decltype(initStorage(""))> storage) {
    db = storage;
}

int DbUser::InsertUser(User newUser) {
    return db->insert<User>(newUser);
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