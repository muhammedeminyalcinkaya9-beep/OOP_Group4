#ifndef USER_H
#define USER_H
#include <string>

class User {
private:
     std::string ID;
     std::string password;
     std::string fullname;
     std::string department;

public:

    User();
    User(std::string ID,
         std::string password,
         std::string fullname,
         std::string department);
    virtual ~User();
};

#endif // USER_H
