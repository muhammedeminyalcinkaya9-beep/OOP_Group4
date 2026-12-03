
#include "UserStorage.h"

#include <fstream>
#include <sstream>

UserStorage::UserStorage(const std::string& path) {
    filePath = path;
    loadFromFile();
}

UserStorage::~UserStorage() {
}

void UserStorage::loadFromFile() {
    users.clear();

    std::ifstream file(filePath);
    if (!file.is_open()) {
        return;
    }

    std::string line;

    while (std::getline(file, line)) {
        std::stringstream ss(line);

        std::string idText;
        std::string name;
        std::string email;

        if (std::getline(ss, idText, '|') &&
            std::getline(ss, name, '|') &&
            std::getline(ss, email)) {

            try {
                int id = std::stoi(idText);
                users.emplace_back(id, name, email);
            }
            catch (...) {
                continue;
            }
        }
    }

    file.close();
}

bool UserStorage::saveToFile() const {
    std::ofstream file(filePath);

    if (!file.is_open()) {
        return false;
    }

    for (const User& user : users) {
        file << user.getId() << "|"
             << user.getName() << "|"
             << user.getEmail() << "\n";
    }

    file.flush();
    file.close();

    return true;
}

bool UserStorage::addUser(const User& user) {
    User existingUser;

    if (findUserById(user.getId(), existingUser)) {
        return false;
    }

    users.push_back(user);

    if (!saveToFile()) {
        users.pop_back();
        return false;
    }

    return true;
}

bool UserStorage::findUserById(int id, User& result) const {
    for (const User& user : users) {
        if (user.getId() == id) {
            result = user;
            return true;
        }
    }

    return false;
}

std::vector<User> UserStorage::getAllUsers() const {
    return users;
}

bool UserStorage::removeUser(int id) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if (it->getId() == id) {
            User backup = *it;
            users.erase(it);

            if (!saveToFile()) {
                users.push_back(backup);
                return false;
            }

            return true;
        }
    }

    return false;
}
