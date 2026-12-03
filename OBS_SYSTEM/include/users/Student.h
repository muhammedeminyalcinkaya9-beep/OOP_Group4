#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"

class Student : public User {
private:
	std::string studentNumber;
	
public:
	Student();
    Student(int userId, std::string userName,
            std::string userEmail, std::string number);
    ~Student();
	
	void setStudentNumber(std::string number);
	std::string getStudentNumber() const;
};

#endif // STUDENT_H
