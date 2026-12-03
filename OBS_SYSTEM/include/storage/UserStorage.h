
#ifndef USERSTORAGE_H
#define USERSTORAGE_H

#include "../users/User.h"
#include <vector>
#include <string>

class UserStorage {
private:
    std::vector<User> users;
    std::string filePath;

    void loadFromFile();
    bool saveToFile() const;

public:
    UserStorage(const std::string& path = "data/users.txt");
    ~UserStorage();

    bool addUser(const User& user);
    bool findUserById(int id, User& result) const;
    std::vector<User> getAllUsers() const;
    bool removeUser(int id);
};

#endif // USERSTORAGE_H
