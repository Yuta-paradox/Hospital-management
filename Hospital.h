#pragma once
#include "Patient.h"
#include "Doctor.h"
#include <string>
#include <vector>

struct Appointment {
    int id{}, patientId{}, doctorId{};
    std::string date, status;
    std::string serialize() const;
    static Appointment deserialize(const std::string& line);
};

struct MedicalRecord {
    int id{}, patientId{};
    std::string date, diagnosis, treatment;
    std::string serialize() const;
    static MedicalRecord deserialize(const std::string& line);
};

struct Bill {
    int id{}, patientId{};
    double amount{};
    std::string description, paymentStatus;
    std::string serialize() const;
    static Bill deserialize(const std::string& line);
};

class Hospital {
    std::vector<Patient> patients;
    std::vector<Doctor> doctors;
    std::vector<Appointment> appointments;
    std::vector<MedicalRecord> records;
    std::vector<Bill> bills;
    int nextId(const std::string& kind) const;
    void loadAll();
    void saveAll() const;
    static std::string clean(const std::string& value);
    static std::string readLine(const std::string& prompt);
    static int readInt(const std::string& prompt, int minValue = 0);
    static double readDouble(const std::string& prompt, double minValue = 0);
    void addPatient();
    void listPatients() const;
    void searchPatient() const;
    void addDoctor();
    void listDoctors() const;
    void bookAppointment();
    void listAppointments() const;
    void cancelAppointment();
    void addMedicalRecord();
    void listMedicalRecords() const;
    void generateBill();
    void listBills() const;
    void markBillPaid();
public:
    Hospital();
    void run();
};