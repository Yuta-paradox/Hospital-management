#pragma once
#include "Person.h"
#include <string>

class Doctor : public Person {
    std::string specialization;
    double fee{};
public:
    Doctor() = default;
    Doctor(int id, const std::string& name, const std::string& phone,
           const std::string& specialization, double fee);
    std::string getSpecialization() const { return specialization; }
    double getFee() const { return fee; }
    std::string role() const override { return "Doctor"; }
    std::string serialize() const;
    static Doctor deserialize(const std::string& line);
    void display() const;
};