#ifndef ACADEMICIAN_H
#define ACADEMICIAN_H
#include "User.h"
#include "AcademicianLayer.h"
#include <string>
class Academician : public User {
private:
    AcademicianLayer academicianLayer; // Academician, AcademicianLayer'in sahibi (composition)

public:
    Academician(std::string ID,
                std::string password,
                std::string fullname,
                std::string department);
    ~Academician();
};

#endif // ACADEMICIAN_H
