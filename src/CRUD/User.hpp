#include "Media.hpp"

class DbUser {
    public:
        DbUser();
        DbUser(std::shared_ptr<decltype(initStorage(""))>);
        ~DbUser();

        void InsertUser(User);
        void DeleteUser(User);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int);
        void UpdateUser(User &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};