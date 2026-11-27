#include "Doctor.h"
#include <iostream>
#include <sstream>

Doctor::Doctor(int i, const std::string& n, const std::string& p,
               const std::string& s, double f)
    : Person(i,n,p), specialization(s), fee(f) {}

std::string Doctor::serialize() const {
    std::ostringstream o;
    o << id << '|' << name << '|' << phone << '|' << specialization << '|' << fee;
    return o.str();
}
Doctor Doctor::deserialize(const std::string& line) {
    std::stringstream s(line); std::string x,n,p,sp;
    int i=0; double f=0;
    std::getline(s,x,'|'); i=std::stoi(x);
    std::getline(s,n,'|'); std::getline(s,p,'|');
    std::getline(s,sp,'|'); std::getline(s,x); f=std::stod(x);
    return Doctor(i,n,p,sp,f);
}
void Doctor::display() const {
    std::cout << "ID: " << id << " | Dr. " << name << " | Phone: " << phone
              << " | Specialization: " << specialization << " | Consultation fee: Rs. "
              << fee << '\n';
}