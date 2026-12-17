#include "PasswordChangeService_Student.h"

#include <sstream>

PasswordChangeService_Student::PasswordChangeService_Student() {
}

PasswordChangeService_Student::~PasswordChangeService_Student() {
}

bool PasswordChangeService_Student::verifyAndUpdatePassword() {
    for (std::string& line : usersList) {
        if (line.empty() || line[0] == '#')
            continue;

        std::stringstream stream(line);
        std::vector<std::string> fields;
        std::string field;

        while (std::getline(stream, field, '|'))
            fields.push_back(field);

        if (fields.size() < 6 || fields[0] != "STUDENT" ||
            fields[1] != studentId || fields[2] != oldPassword)
            continue;

        if (fields.size() == 6)
            fields.push_back("");

        fields[2] = newPassword;
        std::ostringstream updatedLine;
        for (std::size_t i = 0; i < fields.size(); ++i) {
            if (i > 0)
                updatedLine << '|';
            updatedLine << fields[i];
        }

        line = updatedLine.str();
        return true;
    }

    return false;
}

bool PasswordChangeService_Student::changePassword(
    std::string id, std::string oldPass, std::string newPass,
    DataStorageManager& storage) {
    if (id.empty() || oldPass.empty() || newPass.empty() || oldPass == newPass)
        return false;

    studentId = id;
    oldPassword = oldPass;
    newPassword = newPass;

    const std::vector<std::string> originalUsers = storage.getUsersList();
    usersList = originalUsers;

    if (!verifyAndUpdatePassword())
        return false;

    storage.getUsersList() = usersList;
    if (!storage.updateFile("data/users.txt")) {
        printf("günclemedmdi");
        storage.getUsersList() = originalUsers;
        return false;
    }

    return true;
}
