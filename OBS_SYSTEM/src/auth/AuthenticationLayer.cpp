#include "AuthenticationLayer.h"
#include <sstream>

AuthenticationLayer::AuthenticationLayer(DataStorageManager& dtm)
    : dtm(dtm) {
}

AuthenticationLayer::~AuthenticationLayer() {
}

std::unique_ptr<Student> AuthenticationLayer::loginStudent(
    std::string id, std::string password) {

    for (const std::string& line : dtm.getUsersList()) {

        std::string role, savedId, savedPassword;
        int i = 0;

        while (i < line.length() && line[i] != '|')
            role += line[i++];

        i++;

        while (i < line.length() && line[i] != '|')
            savedId += line[i++];

        i++;

        while (i < line.length() && line[i] != '|')
            savedPassword += line[i++];

        if (role == "STUDENT" &&
            savedId == id &&
            savedPassword == password) {

            return std::make_unique<Student>(
                "", savedId, savedPassword, "", "");
        }
    }

    return nullptr;
}

std::unique_ptr<Academician> AuthenticationLayer::loginAcademician(
    std::string id, std::string password) {

    for (const std::string& line : dtm.getUsersList()) {

        std::string role, savedId, savedPassword;
        int i = 0;

        while (i < line.length() && line[i] != '|')
            role += line[i++];

        i++;

        while (i < line.length() && line[i] != '|')
            savedId += line[i++];

        i++;

        while (i < line.length() && line[i] != '|')
            savedPassword += line[i++];

        if (role == "ACADEMICIAN" &&
            savedId == id &&
            savedPassword == password) {

            return std::make_unique<Academician>(
                savedId, savedPassword, "", "");
        }
    }

    return nullptr;
}
