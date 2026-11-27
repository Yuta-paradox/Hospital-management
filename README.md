# Hospital Management System

A menu-driven Hospital Management System developed in **C++** using Object-Oriented Programming (OOP) concepts. It is intended as an academic project and stores records locally in text files.

## Features

- Patient registration, listing and search
- Doctor registration and listing
- Appointment booking, listing and cancellation
- Medical record creation and listing
- Bill generation, listing and payment-status updates
- Persistent storage using file handling
- Input validation and automatically generated record IDs

## OOP concepts

- **Encapsulation:** patient and doctor data is stored in classes with controlled access through public methods.
- **Inheritance:** `Patient` and `Doctor` derive from the abstract `Person` class.
- **Abstraction:** `Person` defines the common interface and the `Hospital` class exposes the application workflow.
- **Polymorphism:** `role()` is a virtual function overridden by `Patient` and `Doctor`.
- **Constructors:** used to initialize objects with their data.

## Project structure

```text
Hospital-Management-System/
├── include/       # Header files and class declarations
├── src/           # C++ implementation files
├── data/          # Runtime text-file storage
├── README.md
├── .gitignore
└── compile.sh
```

## Requirements

- C++17 compatible compiler (G++)
- macOS, Linux or Windows with a suitable C++ toolchain

## Build and run (macOS/Linux)

Open Terminal in the project root and run:

```bash
chmod +x compile.sh
./compile.sh
./hospital
```

Alternatively, compile manually:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/*.cpp -o hospital
./hospital
```

Run the executable from the project root so the relative `data/` directory is found.

## Data files

The program creates/updates these files in `data/`:

- `patients.txt`
- `doctors.txt`
- `appointments.txt`
- `medical_records.txt`
- `bills.txt`

The files use pipe-separated records. The program replaces `|` characters entered in text fields to preserve the file format. Back up the `data/` folder before deleting or modifying records manually.

## Quick test

1. Choose `1` and register a patient.
2. Choose `4` and add a doctor.
3. Choose `6` and book an appointment using the displayed IDs.
4. Choose `9` and add a medical record.
5. Choose `11` and generate a bill.
6. Choose `13` to mark the bill as paid.
7. Choose `0` to exit, run `./hospital` again, and verify that the records remain.

## Limitations

This is a local academic demonstration, not production hospital software. It has no authentication, encryption, database server, concurrency controls, real payment integration, or medical decision support. Do not enter real patient or sensitive health information.

## Author

Add your name, roll number, course and institution here before submission.
