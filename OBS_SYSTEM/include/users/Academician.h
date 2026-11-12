#ifndef ACADEMICIAN_H
#define ACADEMICIAN_H

#include "User.h"

class Academician : public User {
private:
	std::string department;
	
public:
	Academician();
	Academician(int userId, std::string userName,
				std::string userEmail, std::string newDepartment);
	~Academician();
	
	void setDepartment(std::string newDepartment);
	std::string getDepartment() const;
};

#endif // ACADEMICIAN_H
