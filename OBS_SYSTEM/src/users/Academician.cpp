#include "Academician.h"

Academician::Academician() {
	department = "";
}
Academician::Academician(int userId, std::string userName,
						 std::string userEmail,
						 std::string newDepartment)
: User(userId, userName, userEmail) {
	department = newDepartment;
}
Academician::~Academician() {
}

void Academician::setDepartment(std::string newDepartment) {
	department = newDepartment;
}

std::string Academician::getDepartment() const {
	return department;
}
