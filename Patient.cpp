#include "Patient.h"
#include <iostream>
#include <sstream>

Patient::Patient(int i, const std::string& n, const std::string& p,
                 int a, const std::string& g, const std::string& d)
    : Person(i,n,p), age(a), gender(g), diagnosis(d) {}

std::string Patient::serialize() const {
    std::ostringstream o;
    o << id << '|' << name << '|' << phone << '|' << age << '|'
      << gender << '|' << diagnosis;
    return o.str();
}
Patient Patient::deserialize(const std::string& line) {
    std::stringstream s(line); std::string x;
    int i=0, a=0; std::string n,p,g,d;
    std::getline(s,x,'|'); i=std::stoi(x);
    std::getline(s,n,'|'); std::getline(s,p,'|');
    std::getline(s,x,'|'); a=std::stoi(x);
    std::getline(s,g,'|'); std::getline(s,d);
    return Patient(i,n,p,a,g,d);
}
void Patient::display() const {
    std::cout << "ID: " << id << " | Name: " << name << " | Phone: " << phone
              << " | Age: " << age << " | Gender: " << gender
              << " | Diagnosis: " << diagnosis << '\n';
}