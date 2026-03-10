# Quiz Game System (C++ OOP Semester Project)

A **console-based Quiz Game** developed in **C++** as a semester project for the **Object Oriented Programming (OOP)** course.

The system allows users to **create profiles, play quizzes, track scores, and manage quizzes** through a structured file-based system. Instead of using a database, all data is stored and managed using **text files and directories**.

---

## Features

### Player Features
- Create and manage player profiles
- Play quizzes from different categories
- Multiple quiz difficulty levels
- View high scores
- Submit complaints or requests

### Admin / Supervisor Features
- Manage quiz categories
- Add or remove quizzes
- Handle player removal requests
- View complaints from players
- Manage system content

### Game Features
- Menu-driven console interface
- Category-based quiz system
- Multiple difficulty levels
- Score tracking and leaderboard
- Game rules and instructions

---

## Technologies Used

- **Language:** C++
- **Paradigm:** Object Oriented Programming
- **Storage:** File Handling (Text Files)
- **Interface:** Console Based

Concepts used in the project:

- Classes and Objects  
- Encapsulation  
- File Handling  
- Modular Design  
- Menu Driven Programming  

---

## Project Structure

```
.
├── project.cpp
├── database.txt
├── highscores.txt
├── Class Diagram.png
│
├── AllMenu/
│   ├── admin_op.txt
│   ├── categories.txt
│   ├── game_modes.txt
│   ├── Intro.txt
│   ├── login.txt
│   ├── questiontype.txt
│   ├── supervisors_op.txt
│   ├── welcome_admin.txt
│   ├── welcome_player.txt
│   └── welcomeAll.txt
│
├── Game/
│   ├── arrow.txt
│   ├── rules1.txt
│   ├── rules2.txt
│   ├── rules3.txt
│   └── top.txt
│
├── Profiles/
│   └── Player profile files
│
├── Quizs/
│   ├── Category folders
│   │   └── Difficulty level folders
│   │       └── Question files
│
├── ID/
│   ├── lastusedID.txt
│   └── vacantIDs.txt
│
└── Requests/
    ├── complaints.txt
    ├── admin_remove.txt
    ├── player_remove.txt
    └── max.txt
```

---

## Quiz Data Organization

Quizzes are stored using a **hierarchical folder structure**:

```
Quizs/
   Category/
       Difficulty/
           Question Files
```

Example:

```
Quizs/1/1/1.txt
```

Meaning:

- `1` → Quiz category  
- `1` → Difficulty level  
- `1.txt` → Question file  

Each question file contains the **question text, options, and correct answer**.

---

## How to Compile and Run

Compile using a C++ compiler such as **g++**:

```bash
g++ project.cpp -o quizgame
```

Run the program:

```bash
./quizgame
```

---

## Data Storage

The project stores data using **text files instead of a database**.

| File | Purpose |
|-----|------|
| `database.txt` | Stores user login data |
| `highscores.txt` | Global high score leaderboard |
| `Profiles/` | Individual player profiles |
| `Quizs/` | Quiz questions and categories |
| `Requests/` | Complaints and removal requests |
| `ID/` | ID management for users |

---

## Learning Objectives

This project demonstrates:

- Practical use of **Object Oriented Programming**
- Managing persistent data using **file handling**
- Building a **menu-driven console application**
- Designing structured data storage without a database
- Modular organization of a large C++ project

---

## Project Diagram

The project architecture can be seen in:

![Class Diagram](ClassDiagram.png)

---

## License

This project is created for **educational purposes**.
