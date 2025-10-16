
#include "Media.hpp"
#include <string>
#include <vector>

class DbAudio {
    public:
        DbAudio();
        DbAudio(std::shared_ptr<decltype(initStorage(""))>);
        ~DbAudio();

        void InsertAudio(Audio);
        void DeleteAudio(Audio);
        std::vector<Audio> SelectAllAudios();
        Audio SelectOneAudio(int);
        void UpdateAudio(Audio &);
    private:
        std::shared_ptr<decltype(initStorage(""))> db;

};