#ifndef AUTHENTICATIONLAYER_H
#define AUTHENTICATIONLAYER_H

#include <memory>
#include <string>
#include "DataStorageManager.h"
#include "Student.h"
#include "Academician.h"
#include <vector>

class AuthenticationLayer {
private:
    DataStorageManager &dtm; // ortak veri katmani (referans, sahibi degil) sadece parolaya bakcak

    std::vector<std::string> usersList;


public:
    AuthenticationLayer(DataStorageManager& dtm);
    ~AuthenticationLayer();

    // Giris dogruysa Student/Academician nesnesini olusturup dondurur, yanlissa nullptr.
    // Frame'i AuthFrame acar; bu katman GUI'yi bilmez.
    std::unique_ptr<Student> loginStudent(std::string id, std::string password);
    std::unique_ptr<Academician> loginAcademician(std::string id, std::string password);
    bool fillList() const ;
    bool verification();// id ve password oalrak parselayıp bakıcak

};

#endif // AUTHENTICATIONLAYER_H
