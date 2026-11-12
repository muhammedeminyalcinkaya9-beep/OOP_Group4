#include "Academician.h"

Academician::Academician() {
	department = "";
}

Academician::~Academician() {
}

void Academician::setDepartment(std::string newDepartment) {
	department = newDepartment;
}

std::string Academician::getDepartment() const {
	return department;
}
