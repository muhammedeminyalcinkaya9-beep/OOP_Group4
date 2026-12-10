#ifndef PASSWORDCHANGESERVICE_STUDENT_H
#define PASSWORDCHANGESERVICE_STUDENT_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class PasswordChangeService_Student {
private:
    std::string studentId;
    std::string oldPassword;
    std::string newPassword; // Framelerdeki textfield'dan gelecek yeni sifre
    std::vector<std::string> usersList;

    bool verifyAndUpdatePassword(); // Eski sifreyi dogrulayip usersList icinde yeni sifreyle gunceller

public:
    PasswordChangeService_Student();
    ~PasswordChangeService_Student();

    bool changePassword(std::string studentId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);
};

#endif // PASSWORDCHANGESERVICE_STUDENT_H
