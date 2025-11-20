# 🧠 Super Quiz Game

> **A feature-packed trivia application built in C for the Windows Console.**

Unlike simple quizzes, **Super Quiz Game** brings a TV-show-like experience to your terminal. It tests your knowledge, speed, and strategy in a competitive environment.

---

## ✨ Key Features

* 🔥 **Dynamic Gameplay:** Progress through **Easy**, **Medium**, and **Hard** levels. The difficulty increases as you move forward!
* ⏳ **Time Pressure:** Test your reflexes with a strict **15-second countdown** for every question.
* 🆘 **Lifelines:** Stuck on a tough one? You have 3 strategic lifelines:
    * **50-50:** Removes two wrong options.
    * **Skip:** Lets you pass the question without penalty.
    * **Hint:** Gives a contextual clue.
* 🏆 **High Scores:** Integrated **File I/O** system permanently saves player stats, accuracy, and match dates to `scores.txt`.

---

## 🛠️ Technical Stack

* **Language:** C Programming
* **Platform:** Windows Console (Uses `windows.h` & `conio.h`)
* **Core Concepts:** File Handling, Pointers, Structures, Time Manipulation.

## 🚀 How to Run

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/your-username/super-quiz-game.git](https://github.com/your-username/super-quiz-game.git)
    ```
2.  **Compile the code:**
    ```bash
    gcc super_quiz.c -o super_quiz.exe
    ```
3.  **Run the game:**
    ```bash
    ./super_quiz.exe
    ```

## 🎮 Controls

* **A, B, C, D:** Select an answer.
* **L:** Open Lifeline Menu.
* **S:** Quick Skip (if available).
* **H:** Quick Hint (if available).

---

## 👥 Credits

Developed by **ADITYA SAXENA**.

## 📜 License

This project is open-source and available for educational purposes.