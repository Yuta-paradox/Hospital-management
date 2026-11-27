#pragma once
#include "Person.h"
#include <string>

class Patient : public Person {
    int age{};
    std::string gender, diagnosis;
public:
    Patient() = default;
    Patient(int id, const std::string& name, const std::string& phone,
            int age, const std::string& gender, const std::string& diagnosis);
    int getAge() const { return age; }
    std::string getGender() const { return gender; }
    std::string getDiagnosis() const { return diagnosis; }
    std::string role() const override { return "Patient"; }
    std::string serialize() const;
    static Patient deserialize(const std::string& line);
    void display() const;
};