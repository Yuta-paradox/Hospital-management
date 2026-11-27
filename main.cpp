#include "Hospital.h"
#include <iostream>

int main() {
    try {
        Hospital hospital;
        hospital.run();
    } catch (const std::exception& e) {
        std::cerr << "Application error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}