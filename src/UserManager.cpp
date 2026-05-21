#include "UserManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

void UserManager::addUser(const User& user) {
    users.push_back(user);
}

void UserManager::printAll() const {
    for (const User& user : users) {
        std::cout << user << std::endl;
    }
}

User* UserManager::findById(int id) {
    for (User& user : users) {
        if (user.getId() == id) {
            return &user;
        }
    }

    return nullptr;
}

const std::vector<User>& UserManager::getUsers() const {
    return users;
}

void UserManager::loadFromFile(
    const std::string& filename
) {
    users.clear();

    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot open "
                  << filename
                  << std::endl;
        return;
    }

    std::string line;

    getline(file, line);

    while (getline(file, line)) {

        std::stringstream ss(line);
        std::string token;

        getline(ss, token, ',');
        int id = stoi(token);

        getline(ss, token, ',');
        std::string name = token;

        getline(ss, token, ',');
        int age = stoi(token);

        users.push_back(User(id, name, age));
    }

    file.close();
}

void UserManager::saveToFile(
    const std::string& filename
) const {

    std::ofstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Cannot save "
                  << filename
                  << std::endl;
        return;
    }

    file << "id,name,age" << std::endl;

    for (const User& user : users) {

        file << user.getId() << ","
             << user.getName() << ","
             << user.getAge()
             << std::endl;
    }

    file.close();
}

int UserManager::size() const {
    return users.size();
}