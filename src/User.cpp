#include "User.h"

User::User()
    : id(0), name(""), age(0) {}

User::User(
    int id,
    const std::string& name,
    int age
)
    : id(id), name(name), age(age) {}

int User::getId() const {
    return id;
}

std::string User::getName() const {
    return name;
}

int User::getAge() const {
    return age;
}

std::ostream& operator<<(std::ostream& os, const User& user) {
    os << "["
       << user.id
       << "] "
       << user.name
       << " (Age: "
       << user.age
       << ")";

    return os;
}