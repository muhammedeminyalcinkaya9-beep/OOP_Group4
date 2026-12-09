#ifndef USERSERVICE_STUDENT_H
#define USERSERVICE_STUDENT_H
#include "PasswordChangeService_Student.h"
#include"TodoListService_Student.h"
#include "storage/DataStorageManager.h"
class UserService_Student {
private:
    PasswordChangeService_Student pcs_s; // facade pattern kullandığımız için nesne lazım

    TodoListService_Student tls_s;
    DataStorageManager &dtm;
    std::vector<std::string> usersList;


public:
    UserService_Student(PasswordChangeService_Student pcs_s,
                        TodoListService_Student tls_s,
                        DataStorageManager& dtm);
    ~UserService_Student();
    bool initalizeList();// userlisti doldurur
    bool changePassword();// pcs_s.changepassword(vector,password) metodunu çağırcak.

};

#endif // USERSERVICE_STUDENT_H
