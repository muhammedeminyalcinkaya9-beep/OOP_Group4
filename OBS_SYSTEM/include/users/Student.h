#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"
#include "StudentLayer.h"
#include <string>

class Student : public User {
private:
   std::string advisorID;
   StudentLayer studentLayer; // Student, StudentLayer'in sahibi (composition)

public:
    Student(std::string aID,
            std::string ID,
            std::string password,
            std::string fullname,
            std::string department
            );
    ~Student();
};

#endif // STUDENT_H
