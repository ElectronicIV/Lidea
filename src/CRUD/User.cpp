#include <memory>

#include "User.hpp"

using namespace sqlite_orm;

int DbUser::InsertUser(User &newUser) {
    std::vector<User> content = SelectAllUsers();

    for (size_t i = 0; i < content.size(); i++)
        if (content[i].name == newUser.name)
            return content[i].id;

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