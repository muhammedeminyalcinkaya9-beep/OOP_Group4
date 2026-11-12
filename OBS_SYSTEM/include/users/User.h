#ifndef USER_H
#define USER_H

#include <string>

class User {
private:
	int id;
	std::string name;
	std::string email;
	
public:
	User();
	~User();
};

#endif // USER_H
