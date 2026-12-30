#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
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

    std::string getID() const;
    std::string getPassword() const;
    std::string getFullname() const;
    std::string getDepartment() const;

    void setID(const std::string& id);
    void setPassword(const std::string& pass);
    void setFullname(const std::string& name);
    void setDepartment(const std::string& dept);

    // Polymorphism (Abstract User base class)
    virtual std::string getRoleName() const = 0;
};

#endif // USER_H
