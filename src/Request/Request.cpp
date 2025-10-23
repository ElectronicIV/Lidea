#include <cstddef>
#include <iostream>
#include <cpr/api.h>
#include <cpr/cprtypes.h>
#include <cpr/curl_container.h>
#include <nlohmann/detail/conversions/from_json.hpp>

#include <nlohmann/json.hpp>
#include <string>

#include "Request.hpp"

Connexion::Connexion() {
    URL = "https://api.themoviedb.org/3";
    bearer = std::getenv("BEARER");
}

nlohmann::json Connexion::searchByName(std::string name) {
    auto response = cpr::Get(
        cpr::Url{URL + "/search/movie?query=" + name},
        cpr::Header{{"Authorization", "bearer " + bearer},
        {"accept", "application/json"}}
    );
    if (response.error) {
        std::cout << "Request error: " << response.error.message << std::endl;
        return NULL;
    }
    if (response.status_code != 200) {
        std::cout << "HTTP error: " << response.status_code << std::endl;
        return NULL;
    }
    return nlohmann::json::parse(response.text);
}