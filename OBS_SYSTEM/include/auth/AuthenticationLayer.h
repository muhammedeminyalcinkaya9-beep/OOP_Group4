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
    DataStorageManager &dtm; // Shared data layer (reference, non-owning) used for credential checks

    std::vector<std::string> usersList;


public:
    AuthenticationLayer(DataStorageManager& dtm);
    ~AuthenticationLayer();

    // Creates and returns a Student/Academician object if login succeeds, or nullptr if invalid.
    // AuthFrame manages the UI frame; this layer has no GUI dependency.
    std::unique_ptr<Student> loginStudent(std::string id, std::string password);
    std::unique_ptr<Academician> loginAcademician(std::string id, std::string password);
    bool fillList() const ;
    bool verification(); // Parses and verifies ID and password

};

#endif // AUTHENTICATIONLAYER_H
