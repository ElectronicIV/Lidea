#pragma once

#include <vector>

#include "Schema.hpp"

class DbUser {
    public:
        DbUser() = default;
        ~DbUser() = default;

        int InsertUser(User);
        void DeleteUser(User);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int);
        void UpdateUser(User &);

};