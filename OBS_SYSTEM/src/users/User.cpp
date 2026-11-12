#include "User.h"

User::User() {
	id = 0;
	name = "";
	email = "";
}
User::User(int userId, std::string userName, std::string userEmail) {
	id = userId;
	name = userName;
	email = userEmail;
}

User::~User() {
}
int User::getId() const {
	return id;
}

std::string User::getName() const {
	return name;
}

std::string User::getEmail() const {
	return email;
}
