#include "Student.h"

Student::Student(std::string aID,
                 std::string ID,
                 std::string password,
                 std::string fullname,
                 std::string department)
    : User(ID, password, fullname, department),
      advisorID(aID) {
}

Student::~Student() {
}

std::string Student::getAdvisorID() const {
    return advisorID;
}

void Student::setAdvisorID(const std::string& aID) {
    advisorID = aID;
}

StudentLayer& Student::getStudentLayer() {
    return studentLayer;
}

const StudentLayer& Student::getStudentLayer() const {
    return studentLayer;
}

std::string Student::getRoleName() const {
    return "STUDENT";
}
