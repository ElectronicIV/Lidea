#include <iostream>
#include <cpr/api.h>
#include <cpr/cprtypes.h>
#include <cpr/curl_container.h>
#include <nlohmann/detail/conversions/from_json.hpp>

#include <nlohmann/json.hpp>


int test() {
    std::string api_key = "7424c25da4dae6bbdcf04332a5877f46";

    // Send GET request to TMDB API
    auto response = cpr::Get(
        cpr::Url{"https://api.themoviedb.org/3/movie/popular"},
        cpr::Parameters{{"api_key", api_key}}
    );

    // Check for network or HTTP errors
    if (response.error) {
        std::cout << "Request error: " << response.error.message << std::endl;
        return 1;
    }

    if (response.status_code != 200) {
        std::cout << "HTTP error: " << response.status_code << std::endl;
        return 1;
    }

    // Parse JSON response
    nlohmann::json data = nlohmann::json::parse(response.text);

    std::cout << "Popular Movies:\n";
    for (auto& movie : data["results"])
        std::cout << "- " << movie["title"] << " (" << movie["release_date"] << ")\n";
    return 0;
}