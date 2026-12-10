#ifndef PASSWORDCHANGESERVICE_ACADEMICIAN_H
#define PASSWORDCHANGESERVICE_ACADEMICIAN_H

#include <string>
#include <vector>
#include "DataStorageManager.h"

class PasswordChangeService_Academician {
private:
    std::string academicianId;
    std::string oldPassword;
    std::string newPassword;
    std::vector<std::string> usersList;

    bool verifyAndUpdatePassword();

public:
    PasswordChangeService_Academician();
    ~PasswordChangeService_Academician();

    bool changePassword(std::string academicianId,
                        std::string oldPassword,
                        std::string newPassword,
                        DataStorageManager& storage);
};

#endif // PASSWORDCHANGESERVICE_ACADEMICIAN_H
