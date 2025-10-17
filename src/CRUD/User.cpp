#include <memory>

#include "User.hpp"

using namespace sqlite_orm;

int DbUser::InsertUser(User &newUser) {
    return DB->insert<User>(newUser);
}

void DbUser::DeleteUser(User &user) {
    DB->remove<User>(user.id);
}

std::vector<User> DbUser::SelectAllUsers() {
    return DB->get_all<User>();
}

User DbUser::SelectOneUser(int userId) {
    return DB->get<User>(userId);
}

void DbUser::UpdateUser(User &user) {
    DB->update(user);
}