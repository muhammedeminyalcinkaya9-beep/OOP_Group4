#include "Academician.h"

Academician::Academician(std::string ID,
                         std::string password,
                         std::string fullname,
                         std::string department)
    : User(ID, password, fullname, department) {
}

Academician::~Academician() {
}

AcademicianLayer& Academician::getAcademicianLayer() {
    return academicianLayer;
}

const AcademicianLayer& Academician::getAcademicianLayer() const {
    return academicianLayer;
}

std::string Academician::getRoleName() const {
    return "ACADEMICIAN";
}
