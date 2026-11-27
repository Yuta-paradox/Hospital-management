#pragma once
#include <string>

class Person {
protected:
    int id{};
    std::string name, phone;
public:
    Person() = default;
    Person(int id, const std::string& name, const std::string& phone)
        : id(id), name(name), phone(phone) {}
    virtual ~Person() = default;
    int getId() const { return id; }
    std::string getName() const { return name; }
    std::string getPhone() const { return phone; }
    virtual std::string role() const = 0;
};