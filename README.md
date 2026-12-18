# Parking Lot Management System

A menu-driven Parking Lot Management System written in C (C99/C11).

## Features
- 10 categorized parking slots: 4 Bike, 4 Car, and 2 Truck.
- Automatic allocation of the first free slot in the matching category.
- Unique parking tickets starting from 1001.
- Waiting queue using a linked list.
- Automatic assignment of a waiting vehicle when a matching slot becomes free.
- Duration-based billing, rounded up to the next full hour (minimum 1 hour).
- Entry and exit history stored in text files.
- Current parking state saved and restored between program runs.
- Date and time displayed in IST.

## Parking rates
| Vehicle | Slots | Rate |
|---|---:|---:|
| Bike | 1-4 | Rs. 2.00/hour |
| Car | 5-8 | Rs. 5.00/hour |
| Truck | 9-10 | Rs. 10.00/hour |

## Requirements
- GCC compiler
- C99 or later

## Compile
```bash
gcc -std=c99 -Wall -Wextra -o parking_mgmt main.c
```

## Run
Linux/macOS:
```bash
./parking_mgmt
```

Windows (MinGW):
```bash
parking_mgmt.exe
```

## Menu
1. Vehicle Entry
2. Vehicle Exit
3. Display Parking Status
4. View File Records
5. Exit

## Files created while running
- `parking.txt` — current parking slots, waiting queue, and next ticket number.
- `vehicles.txt` — vehicle entry history.
- `parking_history.txt` — vehicle exit and billing history.

These files are created in the program's current working directory. Keep them if you want to retain the saved parking data and history.

## GitHub upload
1. Create a new repository on GitHub named `Parking-Lot-Management-System`.
2. Extract this ZIP file.
3. Open the extracted folder and upload `main.c`, `README.md`, `.gitignore`, and the project documentation PDF.
4. Commit the files.

## Project structure
```text
Parking_Lot_Management_System/
├── main.c
├── README.md
├── .gitignore
└── Project_Documentation.pdf
```

## Note
The source code in `main.c` is the program supplied for this project, organized as a GitHub-ready source file.
