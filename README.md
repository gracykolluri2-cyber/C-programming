# 🎯 Number Guessing Game in C

A simple, interactive command-line game built in C where the player tries to guess a randomly generated secret number within a set range.

## ✨ Features
* **Random Number Generation:** Generates a new, unpredictable number every time the game runs using `srand(time(0))` and `rand()`.
* **Interactive Feedback:** Guides the player after each attempt by indicating whether their guess is too high or too low.
* **Attempt Counter:** Tracks and displays the total number of guesses it took to find the right number.

## 🛠️ Tech Stack
* **Language:** C
* **Compiler:** GCC (or any standard C compiler)

## 🚀 Getting Started

### Prerequisites
Make sure you have a C compiler (like `gcc`) installed on your system. You can check by running:
```bash
gcc --version
```

### How to Compile and Run
1. **Clone the repository:**
   ```bash
   git clone https://github.com
   cd C-programming
   ```

2. **Compile the code:**
   ```bash
   gcc Guess_number.c -o Guess_number
   ```

3. **Run the executable:**
   * **On Windows:**
     ```bash
     Guess_number.exe
     ```
   * **On Linux/macOS:**
     ```bash
     ./Guess_number
     ```

## 💻 Sample Output
```text
Welcome to the Number Guessing Game!
I have selected a number between 1 and 100.

Enter your guess: 50
Too high! Try again.

Enter your guess: 25
Too low! Try again.

Enter your guess: 37
Congratulations! You guessed the number in 3 attempts!
```

## 🧠 Concepts Used
* Standard Input/Output (`stdio.h`)
* Pseudo-random number generation (`stdlib.h` & `time.h`)
* Loops (`do-while` / `while`) and Conditional Statements (`if-else`)

## 🤝 Contributing
Feel free to fork this repository and add new features like difficulty levels (Easy, Medium, Hard) or a limited number of lives!

