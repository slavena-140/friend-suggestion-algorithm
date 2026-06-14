# Friend Suggestion Algorithm (C Terminal Application)

📅 **Date:** 1st Semester (Winter 2024)  
🌱 **Project Status:** Completed (My very first programming project!)

A terminal-based recommendation system written in C. It suggests potential friends to users based on a multi-criteria similarity scoring algorithm. This project was developed as my introduction to software engineering during the "Algorithmization and Foundations of Programming" course.

## 🚀 Features
- **File Database Integration:** Dynamically reads and parses user profiles from a structured text file (`users.txt`).
- **Data Validation & Normalization:** Trims whitespaces, sanitizes input data, and handles edge cases (e.g., age validation between 1-150, empty interest fields).
- **Custom Matching Algorithm:** Computes a similarity score based on shared interests, geographic proximity, and age compatibility.
- **Efficient Sorting:** Uses the standard library's `qsort` with a custom comparator function to output the Top 10 closest matches in descending order.

## 🧠 How the Algorithm Works
The program calculates a **Similarity Score** between the current user and the database profiles using the following weights:
- **Interests Match:** +2 points for each identical interest.
- **Location Match:** +2 points if both users live in the same city.
- **Age Proximity:** +2 points if the age difference is within +/- 5 years.

## 🛠️ Tech Stack & Concepts Demonstrated
- **Language:** C
- **Data Structures:** Custom structs (`typedef struct`), nested arrays.
- **File I/O:** `fopen`, `fgets`, `sscanf` for file streaming and text parsing.
- **String Manipulation:** Low-level pointer manipulation (`memmove`), string cleaning (`tolower`, `strtrim`), and memory safety.
- **Algorithms:** Divide-and-conquer sorting via `qsort`.

## 📁 Project Structure
```text
├── main.c          # Core application logic and algorithm
├── users.txt       # Pre-populated database of users
└── README.md       # Project documentation
```

## ⚙️ Requirements & Execution

This project depends on the Harvard `<cs50.h>` library. Since setting up this library locally on Windows/macOS can be complex, the easiest way to compile and run the application is by using the official CS50 cloud environment.

### Running in the Cloud
1. Navigate to **[cs50.dev](https://cs50.dev/)** and log in with your GitHub account.
2. Upload `main.c` and `users.txt` into your workspace workspace.
3. Open the terminal and simply type:
`make main`
4. Run the executable:
   `./main`
