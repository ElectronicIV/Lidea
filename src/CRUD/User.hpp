#include "Media.hpp"

#pragma once

class DbUser {
    public:
        DbUser() = default;
        DbUser(std::shared_ptr<decltype(initStorage(""))>);
        ~DbUser() = default;

        void InsertUser(User);
        void DeleteUser(User);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int);
        void UpdateUser(User &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};