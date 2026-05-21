#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

class User {
private:
    int id;
    std::string name;
    int age;

public:
    User();

    User(
        int id,
        const std::string& name,
        int age
    );

    int getId() const;
    std::string getName() const;
    int getAge() const;

    friend std::ostream& operator<<(
        std::ostream& os,
        const User& user
    );
};

#endif