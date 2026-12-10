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

std::string User::getID() const {
    return ID;
}

std::string User::getPassword() const {
    return password;
}

std::string User::getFullname() const {
    return fullname;
}

std::string User::getDepartment() const {
    return department;
}

void User::setID(const std::string& id) {
    ID = id;
}

void User::setPassword(const std::string& pass) {
    password = pass;
}

void User::setFullname(const std::string& name) {
    fullname = name;
}

void User::setDepartment(const std::string& dept) {
    department = dept;
}
