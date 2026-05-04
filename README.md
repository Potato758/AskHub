# AskHub - Anonymous Q&A Console App

A simple, lightweight **console-based** anonymous question and answer platform written in C++.  
Inspired by Ask.fm, users can ask questions (anonymously or publicly) and answer them.

---

## Features

### User System
- **Sign Up** – Create a new account with username, password, and display name
- **Login** – Secure authentication
- Support for **anonymous questions** (toggle per user)

### Core Features
- **Ask Questions** – Send questions to any user (public or anonymous)
- **Answer Questions** – Reply to questions received
- **View Questions To Me** – See all questions sent to you
- **View Questions From Me** – See all questions you've asked
- **Delete Question** – Remove your own questions
- **List System Users** – Browse all registered users
- **Feed** – Global feed of answered questions
- **Logout** – Return to login screen

### Technical Features
- Persistent data storage using text files (`users.txt`, `questions.txt`)
- Clean terminal UI with numbered menus
- Input validation and error handling
- Supports spaces in questions and answers

---

## How to Use

### Prerequisites
- C++20 or later compiler (supports `<format>`, `<ranges>`, etc.)
- Recommended: GCC 11+, Clang 14+, or MSVC 19.30+

### Build & Run

```bash
# Clone the repository
git clone https://github.com/Potato758/AskHub.git
cd askhub

# Compile
g++ -std=c++20 -O2 askhub.cpp -o askhub

# Run
./askhub
```

---

## Future Enhancements

- Password hashing
- Question threading / replies
- Search users
- Edit profile
