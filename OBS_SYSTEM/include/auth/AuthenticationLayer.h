#ifndef AUTHENTICATIONLAYER_H
#define AUTHENTICATIONLAYER_H

#include <memory>
#include <string>
#include "DataStorageManager.h"
#include "Student.h"
#include "Academician.h"

class AuthenticationLayer {
private:
    DataStorageManager& dtm; // ortak veri katmani (referans, sahibi degil)

public:
    AuthenticationLayer(DataStorageManager& dtm);
    ~AuthenticationLayer();

    // Giris dogruysa Student/Academician nesnesini olusturup dondurur, yanlissa nullptr.
    // Frame'i AuthFrame acar; bu katman GUI'yi bilmez.
    std::unique_ptr<Student> loginStudent(std::string id, std::string password);
    std::unique_ptr<Academician> loginAcademician(std::string id, std::string password);
};

#endif // AUTHENTICATIONLAYER_H
