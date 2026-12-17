# Carnival City Admin System

A C++ console-based reservation and client data management tool for reading, analyzing, sorting, and updating movie booking records from a comma-separated data file (`clients_info.dat`).

## Features

* **Replace Reference Digits:** Batch-updates the first two digits of every client's booking reference number.
* **Sort & Export Report:** Sorts client records in descending order by surname and exports the formatted report to a user-specified text file (e.g., `Movie_report.txt`).
* **Count by Movie Type:** Prompts for a genre (`Action`, `Horror`, `Animation`, case-insensitive) and counts how many bookings match.
* **Revenue by Movie Type:** Calculates the total reservation revenue (in `R`) for a selected movie genre.
* **Total Revenue:** Computes the combined revenue across all movie reservations in the dataset.
* **Character Occurrence Counter:** Counts how many times a specific character appears across the entire data file (case-insensitive).

## Data Format (`clients_info.dat`)

Each line in `clients_info.dat` represents one booking with **7 comma-separated fields**:

```text
Surname, First Name, Movie Title, Movie Type, Seat/Code, Amount, Reference Number
```

### Example Record

```text
Venter, Wacko, Never Mind, Action, A_01, 180, 134QY78
Mthemu, Thando, Toughest Journey, Action, V_01, 220, 1267JJ67
Black, Jason, Scream, Horror, H_01, 120, 9098AC881
```

## Project Structure

```text
carnival-city-admin/
├── main.cpp            # Source code (Carnival_city class & menu loop)
├── clients_info.dat    # Input dataset of client movie reservations
└── README.md           # Project documentation
```

## How to Compile & Run

Make sure `clients_info.dat` is in the same directory as the compiled executable.

```bash
# Compile with g++
g++ -std=c++17 -Wall -Wextra main.cpp -o carnival_city

# Run the program
./carnival_city
```

When prompted for the input file name, enter:

```text
clients_info.dat
```

## Menu Options

```text
1. Replace First 2 Digits of Reference Numbers
2. Display and Save Sorted Client Data (Movie Report)
3. Count Specific Movie Type Reservations
4. Calculate Total Revenue by Movie Type
5. Calculate Total Revenue for All Reservations
6. Check Occurrence of a Character in File
0. Exit System
```

## Concepts Demonstrated

* Object-oriented design (`class` with public/private member functions)
* File I/O (`ifstream`, `ofstream`, stream cursor reset with `clear()` & `seekg(0)`)
* Dynamic memory allocation (`string**` 2D array)
* String parsing and case-insensitive normalization (`std::transform`, `::tolower`)
* Menu-driven control flow (`switch`, loops)

## Future Improvements

* Add a destructor (`~Carnival_city()`) to properly free dynamically allocated memory.
* Allow users to open any valid input file path instead of requiring the exact filename `clients_info.dat`.
* Add defensive checks around `stoi()` and empty/malformed file lines.
