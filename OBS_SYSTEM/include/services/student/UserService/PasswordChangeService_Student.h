#ifndef PASSWORDCHANGESERVICE_STUDENT_H
#define PASSWORDCHANGESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class PasswordChangeService_Student {
private:
    std::string studentId;
    std::string oldPassword;
    std::string newPassword; // New password received from the UI text field
    std::vector<std::string> usersList;

    bool verifyAndUpdatePassword(); // Verifies old password and updates usersList with the new password

public:
    PasswordChangeService_Student();
    ~PasswordChangeService_Student();

    bool changePassword(std::string studentId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);
};

#endif // PASSWORDCHANGESERVICE_STUDENT_H
