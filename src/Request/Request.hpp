
#include "nlohmann/json_fwd.hpp"
#include <string>

class Connexion {
    public:
        Connexion();
        ~Connexion() = default;

        nlohmann::json searchByName(std::string name);
    private:
       std::string URL;
       std::string bearer;

};

int test(std::string name);
