#include "Student.h"

Student::Student() {
	studentNumber = "";
}
Student::Student(int userId, std::string userName,
                  std::string userEmail, std::string number)
     : User(userId, userName, userEmail) {
     studentNumber = number;
 }

Student::~Student() {
}

void Student::setStudentNumber(std::string number) {
    studentNumber = number;
}

std::string Student::getStudentNumber() const {
	return studentNumber;
}
