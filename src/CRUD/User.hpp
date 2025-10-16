#include "database.hpp"

class DbUser {
    public:
        DbUser(std::string file,
            std::shared_ptr<decltype(initStorage(file))>);
        ~DbUser();

        void InsertUser(User);
        void DeleteUser(User);
        std::vector<User> SelectAllUsers();
        User SelectOneUser(int);
        void UpdateUser(User &);
    private:
        std::string filename;
        std::shared_ptr<decltype(initStorage(""))> db;

};