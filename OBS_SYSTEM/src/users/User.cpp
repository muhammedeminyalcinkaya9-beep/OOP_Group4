#include "User.h"

User::User() {
}

User::User(std::string ID,
           std::string password,
           std::string fullname,
           std::string department)
    : ID(ID), password(password), fullname(fullname), department(department) {
}

User::~User() {
}
