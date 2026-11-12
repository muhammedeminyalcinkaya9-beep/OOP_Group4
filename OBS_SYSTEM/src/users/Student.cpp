#include "Student.h"

Student::Student() {
	studentNumber = "";
}

Student::~Student() {
}

void Student::setStudentNumber(std::string number) {
	studentNumber = number;
}

std::string Student::getStudentNumber() const {
	return studentNumber;
}
