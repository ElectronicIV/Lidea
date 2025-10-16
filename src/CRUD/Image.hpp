#include "database.hpp"

class DbImage {
    public:
        DbImage(std::string file,
            std::shared_ptr<decltype(initStorage(file))>);
        ~DbImage();

        void InsertImage(Image);
        void DeleteImage(Image);
        std::vector<Image> SelectAllImages();
        Image SelectOneImage(int);
        void UpdateImage(Image &);
    private:
        std::string filename;
        std::shared_ptr<decltype(initStorage(""))> db;

};