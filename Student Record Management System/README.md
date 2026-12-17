# 🎓 Student Record Management System in C

A menu-driven command-line application written in **C** that stores, searches, updates, and deletes student academic records permanently using **structures** and **binary file handling**.

## ✨ Features

* ➕ **Add Student:** Appends new student records (Roll Number, Full Name, and CGPA) to a binary file (`students.dat`).
* 📋 **Display All Records:** Reads and formats all stored student entries into a clean console table.
* 🔍 **Search by Roll Number:** Quickly locates and displays a specific student's details.
* ✏️ **Update Record:** Modifies an existing student's name and CGPA in place using file pointer positioning.
* 🗑️ **Delete Record:** Safely removes a record by rewriting valid entries to a temporary file.

## 🛠️ C Concepts Used

* **Structures (`struct`):** Grouping student attributes (`int`, `char`, `float`) into a single data type.
* **Binary File I/O:** Using `fopen()`, `fwrite()`, `fread()`, `remove()`, and `rename()` for persistent storage.
* **File Pointer Navigation:** Using `fseek()` with `SEEK_CUR` to overwrite records directly in the file.
* **Modular Functions & Input Handling:** Separating CRUD operations into dedicated functions with buffer clearing.

## 🚀 How to Compile & Run

```bash
gcc student_management.c -o student_sys
./student_sys
```
