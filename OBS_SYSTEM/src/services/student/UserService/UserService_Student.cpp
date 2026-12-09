#include "UserService_Student.h"

UserService_Student::UserService_Student(PasswordChangeService_Student pcs_s,
                                         TodoListService_Student tls_s,
                                         DataStorageManager& dtm)
    : pcs_s(pcs_s), tls_s(tls_s), dtm(dtm) {
}

UserService_Student::~UserService_Student() {
}

bool UserService_Student::initalizeList() {
    usersList = dtm.getUsersList();
    return !usersList.empty();
}

bool UserService_Student::changePassword() {
    return pcs_s.changePassword(usersList);
}
