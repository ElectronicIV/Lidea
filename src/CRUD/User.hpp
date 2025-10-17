#pragma once

#include <vector>

#include "Schema.hpp"

class DbUser {
    public:
        DbUser() = default;
        ~DbUser() = default;

        int InsertUser(User &newUser);
        void DeleteUser(User &user);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int userId);
        void UpdateUser(User &user);

};