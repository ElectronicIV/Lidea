#include <memory>
#include <vector>

#include "Media.hpp"

class DbImage {
    public:
        DbImage();
        DbImage(std::shared_ptr<decltype(initStorage(""))>);
        ~DbImage();

        void InsertImage(Image);
        void DeleteImage(Image);
        std::vector<Image> SelectAllImages();
        Image SelectOneImage(int);
        void UpdateImage(Image &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};