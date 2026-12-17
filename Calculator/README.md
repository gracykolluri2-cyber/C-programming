# 🧮 Simple Calculator in C

A menu-driven command-line calculator written in C that performs basic and scientific arithmetic operations with built-in error handling for invalid inputs and division by zero.

## ✨ Features

- ➕ **Addition (`+`)**: Adds two numbers.
- ➖ **Subtraction (`-`)**: Subtracts the second number from the first.
- ✖️ **Multiplication (`*`)**: Multiplies two numbers.
- ➗ **Division (`/`)**: Divides two numbers with zero-divisor validation.
- 🔢 **Modulus (`%`)**: Computes the remainder of integer division with zero-divisor validation.
- ⚡ **Power (`^`)**: Raises a base number to an exponent using `<math.h>`.
- 🔄 **Continuous Loop**: Runs repeatedly until the user selects the **Exit** option.

## 🛠️ Technologies Used

- **Language**: C
- **Standard Libraries**: `<stdio.h>`, `<math.h>`
- **Compiler**: GCC

## 🚀 How to Compile and Run

1. Open your terminal and navigate to the `Calculator` directory:
   ```bash
   cd Calculator
   ```

2. Compile the program (include `-lm` to link the math library on Linux/macOS):
   ```bash
   gcc Simple_calculator.c -o calculator -lm
   ```
   *(On Windows with MinGW, you can run `gcc Simple_calculator.c -o calculator.exe`)*

3. Run the executable:
   ```bash
   ./calculator
   ```

## 💻 Example Usage

```text
------------------------------
Welcome to 2 simple calculator
1.Addition
2.Subtraction
3.Multiplication
4.Division
5.Modulus
6.Power
7.Exit
Enter your choice: 1
Enter first number: 12.5
Enter second number: 7.5

Result of operation is: 20.00
```

## 🛡️ Error Handling

- ⚠️ **Invalid Menu Choice**: Displays an error message if a number outside `1–7` is entered and reloads the menu.
- 🚫 **Division / Modulus by Zero**: Checks if the second operand is `0` and returns `NAN` (Not-a-Number) with an error message instead of crashing.

- **Division / Modulus by Zero**: Checks if the second operand is `0` and returns `NAN` (Not-a-Number) with an error message instead of crashing.

