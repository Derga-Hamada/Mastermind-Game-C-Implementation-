# 🔴 Mastermind Game (C Implementation)

A classic **Mastermind** board game implementation using pure C. This project features a robust logic system for calculating exact and partial matches and a colorful Text-Based User Interface (TUI) optimized for the terminal.

![Language](https://img.shields.io/badge/Language-C-blue)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux-lightgrey)
![Status](https://img.shields.io/badge/Status-Completed-success)

## 📖 Project Overview

This project was developed as a core assignment for the **Algorithmics** course. The goal was to translate complex logic—specifically the feedback mechanism of the Mastermind game—into structured C code without relying on external GUI libraries.

- **Completion Date:** December 20, 2023
- **Context:** Academic Project (Algorithmics Module)

## 🎮 Features

* **Smart Feedback Algorithm:** Accurately calculates "Red" pegs (correct color & position) and "White" pegs (correct color only) without overlap errors.
* **Colored Interface:** Uses ANSI escape codes to render colored pegs in the terminal for a better user experience.
* **Input Validation:** Robust error handling for invalid numbers or out-of-range inputs.
* **Dynamic History:** Displays the board history after every turn, mimicking the real board game experience.
* **Cross-Platform:** Runs smoothly on both Windows (via MinGW/GCC) and Linux environments.

## 🚀 How to Run

### Prerequisites
You need a C compiler installed (e.g., GCC).

### Compilation
Open your terminal in the project directory and run:

```bash
gcc mastermind.c -o mastermind
