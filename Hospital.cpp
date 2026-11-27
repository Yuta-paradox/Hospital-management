#include "Hospital.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <iomanip>
#include <algorithm>
#include <cctype>

namespace {
const std::string DATA = "data/";
template<class T, class Parser>
void loadFile(const std::string& path, std::vector<T>& items, Parser parser) {
    std::ifstream in(path); std::string line;
    while (std::getline(in,line)) {
        if (line.empty()) continue;
        try { items.push_back(parser(line)); } catch (...) {
            std::cerr << "Warning: skipped invalid row in " << path << '\n';
        }
    }
}
template<class T>
void saveFile(const std::string& path, const std::vector<T>& items) {
    std::ofstream out(path);
    for (const auto& item : items) out << item.serialize() << '\n';
}
}

std::string Appointment::serialize() const {
    return std::to_string(id)+"|"+std::to_string(patientId)+"|"+
           std::to_string(doctorId)+"|"+date+"|"+status;
}
Appointment Appointment::deserialize(const std::string& line) {
    std::stringstream s(line); std::string x; Appointment a;
    std::getline(s,x,'|'); a.id=std::stoi(x);
    std::getline(s,x,'|'); a.patientId=std::stoi(x);
    std::getline(s,x,'|'); a.doctorId=std::stoi(x);
    std::getline(s,a.date,'|'); std::getline(s,a.status);
    return a;
}
std::string MedicalRecord::serialize() const {
    return std::to_string(id)+"|"+std::to_string(patientId)+"|"+date+"|"+diagnosis+"|"+treatment;
}
MedicalRecord MedicalRecord::deserialize(const std::string& line) {
    std::stringstream s(line); std::string x; MedicalRecord r;
    std::getline(s,x,'|'); r.id=std::stoi(x);
    std::getline(s,x,'|'); r.patientId=std::stoi(x);
    std::getline(s,r.date,'|'); std::getline(s,r.diagnosis,'|'); std::getline(s,r.treatment);
    return r;
}
std::string Bill::serialize() const {
    std::ostringstream o; o << id << '|' << patientId << '|' << amount << '|'
        << description << '|' << paymentStatus; return o.str();
}
Bill Bill::deserialize(const std::string& line) {
    std::stringstream s(line); std::string x; Bill b;
    std::getline(s,x,'|'); b.id=std::stoi(x);
    std::getline(s,x,'|'); b.patientId=std::stoi(x);
    std::getline(s,x,'|'); b.amount=std::stod(x);
    std::getline(s,b.description,'|'); std::getline(s,b.paymentStatus);
    return b;
}

Hospital::Hospital() { loadAll(); }
std::string Hospital::clean(const std::string& v) {
    std::string s=v;
    std::replace(s.begin(),s.end(),'|','/');
    return s;
}
std::string Hospital::readLine(const std::string& prompt) {
    std::cout << prompt; std::string s; std::getline(std::cin,s); return clean(s);
}
int Hospital::readInt(const std::string& prompt, int minValue) {
    while (true) {
        std::cout << prompt; int v;
        if (std::cin >> v && v >= minValue) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n'); return v;
        }
        std::cout << "Invalid number. Try again.\n"; std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }
}
double Hospital::readDouble(const std::string& prompt, double minValue) {
    while (true) {
        std::cout << prompt; double v;
        if (std::cin >> v && v >= minValue) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n'); return v;
        }
        std::cout << "Invalid amount. Try again.\n"; std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');
    }
}
int Hospital::nextId(const std::string& kind) const {
    int m=0;
    if(kind=="P") for(auto& x:patients) m=std::max(m,x.getId());
    if(kind=="D") for(auto& x:doctors) m=std::max(m,x.getId());
    if(kind=="A") for(auto& x:appointments) m=std::max(m,x.id);
    if(kind=="R") for(auto& x:records) m=std::max(m,x.id);
    if(kind=="B") for(auto& x:bills) m=std::max(m,x.id);
    return m+1;
}
void Hospital::loadAll() {
    loadFile(DATA+"patients.txt",patients,Patient::deserialize);
    loadFile(DATA+"doctors.txt",doctors,Doctor::deserialize);
    loadFile(DATA+"appointments.txt",appointments,Appointment::deserialize);
    loadFile(DATA+"medical_records.txt",records,MedicalRecord::deserialize);
    loadFile(DATA+"bills.txt",bills,Bill::deserialize);
}
void Hospital::saveAll() const {
    saveFile(DATA+"patients.txt",patients); saveFile(DATA+"doctors.txt",doctors);
    saveFile(DATA+"appointments.txt",appointments); saveFile(DATA+"medical_records.txt",records);
    saveFile(DATA+"bills.txt",bills);
}
void Hospital::addPatient() {
    std::cout << "\n--- Register Patient ---\n";
    int id=nextId("P"); auto name=readLine("Full name: ");
    auto phone=readLine("Phone: "); int age=readInt("Age: ",1);
    auto gender=readLine("Gender: "); auto diagnosis=readLine("Initial diagnosis: ");
    patients.emplace_back(id,name,phone,age,gender,diagnosis); saveAll();
    std::cout << "Patient registered. Patient ID: " << id << "\n";
}
void Hospital::listPatients() const {
    std::cout << "\n--- Patient List ---\n";
    if(patients.empty()) std::cout << "No patients registered.\n";
    for(const auto& p:patients) p.display();
}
void Hospital::searchPatient() const {
    int id=readInt("Enter patient ID: ",1);
    for(const auto& p:patients) if(p.getId()==id) { p.display(); return; }
    std::cout << "Patient not found.\n";
}
void Hospital::addDoctor() {
    std::cout << "\n--- Add Doctor ---\n";
    int id=nextId("D"); auto name=readLine("Doctor name: ");
    auto phone=readLine("Phone: "); auto spec=readLine("Specialization: ");
    double fee=readDouble("Consultation fee (Rs.): ",0);
    doctors.emplace_back(id,name,phone,spec,fee); saveAll();
    std::cout << "Doctor added. Doctor ID: " << id << "\n";
}
void Hospital::listDoctors() const {
    std::cout << "\n--- Doctor List ---\n";
    if(doctors.empty()) std::cout << "No doctors registered.\n";
    for(const auto& d:doctors) d.display();
}
void Hospital::bookAppointment() {
    if(patients.empty() || doctors.empty()) {
        std::cout << "Register at least one patient and one doctor first.\n"; return;
    }
    listPatients(); int pid=readInt("Patient ID: ",1);
    bool p=false; for(auto& x:patients) if(x.getId()==pid) p=true;
    if(!p) { std::cout << "Patient ID not found.\n"; return; }
    listDoctors(); int did=readInt("Doctor ID: ",1);
    bool d=false; for(auto& x:doctors) if(x.getId()==did) d=true;
    if(!d) { std::cout << "Doctor ID not found.\n"; return; }
    auto date=readLine("Appointment date/time (e.g. 28-11-2026 10:30 AM): ");
    appointments.push_back({nextId("A"),pid,did,date,"Booked"}); saveAll();
    std::cout << "Appointment booked successfully.\n";
}
void Hospital::listAppointments() const {
    std::cout << "\n--- Appointments ---\n";
    if(appointments.empty()) std::cout << "No appointments found.\n";
    for(const auto& a:appointments)
        std::cout << "Appointment #" << a.id << " | Patient ID: " << a.patientId
                  << " | Doctor ID: " << a.doctorId << " | " << a.date
                  << " | Status: " << a.status << '\n';
}
void Hospital::cancelAppointment() {
    listAppointments(); int id=readInt("Appointment ID to cancel: ",1);
    for(auto& a:appointments) if(a.id==id && a.status=="Booked") {
        a.status="Cancelled"; saveAll(); std::cout << "Appointment cancelled.\n"; return;
    }
    std::cout << "Active appointment not found.\n";
}
void Hospital::addMedicalRecord() {
    if(patients.empty()) { std::cout << "Register a patient first.\n"; return; }
    listPatients(); int pid=readInt("Patient ID: ",1);
    bool found=false; for(auto& p:patients) if(p.getId()==pid) found=true;
    if(!found) { std::cout << "Patient not found.\n"; return; }
    auto date=readLine("Record date: "); auto diagnosis=readLine("Diagnosis: ");
    auto treatment=readLine("Treatment/notes: ");
    records.push_back({nextId("R"),pid,date,diagnosis,treatment}); saveAll();
    std::cout << "Medical record saved.\n";
}
void Hospital::listMedicalRecords() const {
    std::cout << "\n--- Medical Records ---\n";
    if(records.empty()) std::cout << "No records found.\n";
    for(const auto& r:records)
        std::cout << "Record #" << r.id << " | Patient ID: " << r.patientId
                  << " | Date: " << r.date << " | Diagnosis: " << r.diagnosis
                  << " | Treatment: " << r.treatment << '\n';
}
void Hospital::generateBill() {
    if(patients.empty()) { std::cout << "Register a patient first.\n"; return; }
    listPatients(); int pid=readInt("Patient ID: ",1);
    bool found=false; for(auto& p:patients) if(p.getId()==pid) found=true;
    if(!found) { std::cout << "Patient not found.\n"; return; }
    auto desc=readLine("Bill description: "); double amount=readDouble("Amount (Rs.): ",0);
    bills.push_back({nextId("B"),pid,amount,desc,"Unpaid"}); saveAll();
    std::cout << "Bill generated. Bill ID: " << bills.back().id << '\n';
}
void Hospital::listBills() const {
    std::cout << "\n--- Billing Records ---\n";
    if(bills.empty()) std::cout << "No bills found.\n";
    for(const auto& b:bills)
        std::cout << "Bill #" << b.id << " | Patient ID: " << b.patientId
                  << " | " << b.description << " | Rs. " << std::fixed
                  << std::setprecision(2) << b.amount << " | " << b.paymentStatus << '\n';
}
void Hospital::markBillPaid() {
    listBills(); int id=readInt("Bill ID to mark paid: ",1);
    for(auto& b:bills) if(b.id==id) {
        b.paymentStatus="Paid"; saveAll(); std::cout << "Payment status updated.\n"; return;
    }
    std::cout << "Bill not found.\n";
}
void Hospital::run() {
    while(true) {
        std::cout << "\n========================================\n"
                  << "       HOSPITAL MANAGEMENT SYSTEM\n"
                  << "========================================\n"
                  << "1. Register Patient\n2. View Patients\n3. Search Patient\n"
                  << "4. Add Doctor\n5. View Doctors\n6. Book Appointment\n"
                  << "7. View Appointments\n8. Cancel Appointment\n"
                  << "9. Add Medical Record\n10. View Medical Records\n"
                  << "11. Generate Bill\n12. View Bills\n13. Mark Bill as Paid\n"
                  << "0. Save and Exit\n";
        int c=readInt("Enter choice: ",0);
        switch(c) {
            case 1:addPatient();break; case 2:listPatients();break;
            case 3:searchPatient();break; case 4:addDoctor();break;
            case 5:listDoctors();break; case 6:bookAppointment();break;
            case 7:listAppointments();break; case 8:cancelAppointment();break;
            case 9:addMedicalRecord();break; case 10:listMedicalRecords();break;
            case 11:generateBill();break; case 12:listBills();break;
            case 13:markBillPaid();break;
            case 0:saveAll();std::cout<<"Data saved. Goodbye!\n";return;
            default:std::cout<<"Invalid menu option.\n";
        }
    }
}