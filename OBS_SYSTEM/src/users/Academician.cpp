#include "Academician.h"

Academician::Academician(std::string ID,
                         std::string password,
                         std::string fullname,
                         std::string department)
    : User(ID, password, fullname, department) {
}

Academician::~Academician() {
}
