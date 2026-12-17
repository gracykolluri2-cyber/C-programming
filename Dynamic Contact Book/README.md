# 📇 Dynamic Contact Book in C

A command-line contact management application written in **C** that uses **dynamic heap memory allocation** (`malloc`, `realloc`, `free`) to expand storage capacity automatically as new contacts are added.

## ✨ Features

* ➕ **Dynamic Capacity Expansion:** Starts with a small initial capacity and automatically doubles heap memory using `realloc()` whenever the list fills up.
* 📋 **Formatted Contact Directory:** Displays all saved contacts (Name, Phone, Email) in a clean console table.
* 🔍 **Partial Name Search:** Finds matching contacts instantly using substring matching (`strstr()`).
* 🔤 **Alphabetical Sorting:** Sorts contacts by name using C's built-in `qsort()` and a custom comparator function.
* 🗑️ **Delete Contacts:** Removes any selected contact and shifts remaining entries cleanly.

## 🛠️ C Concepts Used

* **Dynamic Memory Management:** Using `malloc()`, `realloc()`, and `free()` safely with `NULL` pointer checks to prevent memory leaks.
* **Pointers & Structures (`typedef struct`):** Passing double/updated pointers across modular functions.
* **Function Pointers (`qsort`):** Implementing a custom `compareNames` comparator using `strcmp()`.
* **Safe String & Buffer Handling:** Using `fgets()` and `strcspn()` to prevent buffer overflows and newline bugs.

## 🚀 How to Compile & Run

```bash
gcc dynamic_contact_book.c -o contact_book
./contact_book
```


