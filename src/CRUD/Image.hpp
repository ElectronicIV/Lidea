#include <memory>
#include <vector>

#include "Schema.hpp"

#pragma once

class DbImage {
    public:
        DbImage() = default;
        DbImage(std::shared_ptr<decltype(initStorage(""))>);
        ~DbImage() = default;

        int InsertImage(Image);
        void DeleteImage(Image);
        std::vector<Image> SelectAllImages();
        Image SelectOneImage(int);
        void UpdateImage(Image &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};