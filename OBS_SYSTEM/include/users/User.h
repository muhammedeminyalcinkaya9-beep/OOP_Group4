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
	User(int userId, std::string userName, std::string userEmail);
	~User();
	
	int getId() const;
	std::string getName() const;
    std::string getEmail() const;
    void setId(int userId);
    void setName(std::string userName);
    void setEmail(std::string userEmail);

};


#endif // USER_H
