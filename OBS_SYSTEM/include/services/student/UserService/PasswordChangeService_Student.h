#ifndef PASSWORDCHANGESERVICE_STUDENT_H
#define PASSWORDCHANGESERVICE_STUDENT_H
#include <string>
#include <vector>

class PasswordChangeService_Student {
private:
    std::string newPassword;// bu yeni password olcak framlerdeki textfielddan gelicek

    bool updatePassword() const;// helper method
public:
    PasswordChangeService_Student(std::string formerPassword);
    ~PasswordChangeService_Student();
    bool changePassword(std::vector<std::string> usersList);

};

#endif // PASSWORDCHANGESERVICE_STUDENT_H
