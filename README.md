[README_library.md](https://github.com/user-attachments/files/35936929/README_library.md)
# Library Management System

A console program written in C that keeps track of library books: adding them, searching for them, issuing them to borrowers, returning them, and listing books that are overdue. It is built as a learning project to practise structures, arrays, functions, string handling and input validation.

## Features

- Add a book with a unique ID, title and author
- View every book with its status (Available or Issued)
- Search for a book by ID and see who has it and when it is due
- Issue an available book to a borrower with a due date
- Return an issued book
- Check for overdue books against a reference date you enter
- Rejects duplicate book IDs, invalid menu input and invalid dates
- Exits cleanly when the input ends

## Requirements

- A C compiler such as `gcc` or `clang`, with C99 or later
- A terminal

No extra libraries are needed. The program uses only `stdio.h` and `string.h`.

## Building

```
gcc library_management.c -o library -Wall -Wextra
```

On Windows with MinGW:

```
gcc library_management.c -o library.exe -Wall -Wextra
```

A successful build prints nothing.

## Running

On Linux or macOS:

```
./library
```

On Windows:

```
library.exe
```

## Menu

```
=== LIBRARY MANAGEMENT SYSTEM ===
1. Add book
2. View all books
3. Search book
4. Issue book
5. Return book
6. Check overdue books
7. Exit
Enter your choice:
```

| Option | What it asks for | What it does |
|--------|------------------|--------------|
| 1 | Book ID, title, author | Adds a new book as Available. IDs must be unique. |
| 2 | Nothing | Shows a table of all books with their status. |
| 3 | Book ID | Shows the title, author and status. If issued, also shows the borrower and due date. |
| 4 | Book ID, borrower name, due date (DD MM YYYY) | Issues an available book. |
| 5 | Book ID | Returns an issued book and clears the borrower details. |
| 6 | Today's date (DD MM YYYY) | Lists every issued book whose due date is earlier than that date. |
| 7 | Nothing | Exits the program. |

## Sample session

```
Enter your choice: 1
Enter book ID: 101
Enter title: The Alchemist
Enter author: Paulo Coelho
Book added successfully.

Enter your choice: 4
Enter book ID to issue: 101
Enter borrower name: Ravi
Enter due date (DD MM YYYY): 10 12 2026
Book issued successfully.

Enter your choice: 6
Enter today's date (DD MM YYYY): 20 12 2026

--- OVERDUE BOOKS ---
The Alchemist (borrowed by Ravi, due 10-12-2026)
Total overdue: 1
```

## How it works

- Each book is stored in a `struct Book`, and all books sit in an array of up to 100 entries.
- `findBook()` searches the array for an ID and returns its position, or -1 if it isn't there.
- Dates are converted into one number in the form YYYYMMDD, so an earlier date always has a smaller number. The overdue check uses this to compare the due date with the reference date.
- `flushInput()` clears leftover characters after each read, so a stray Enter key is not taken as the next answer.
- The main loop repeats the menu until you choose 7 or the input ends.

## Input rules

- **Book ID:** must be a whole number. Other input prints `Invalid ID` and returns to the menu.
- **Title and author:** read as full lines, so spaces are allowed. Titles are stored up to 49 characters and names up to 39 characters; longer text is cut short.
- **Dates:** must be three numbers separated by spaces, such as `10 12 2026`. The day must be 1 to 31, the month 1 to 12, and the year above 0. The check does not know how many days each month has, so `31 02 2026` is accepted.

## Known limitations

- Data is kept in memory only. Everything is lost when the program closes.
- Holds up to 100 books.
- Each book ID is one copy. A title cannot be issued to two people at the same time.
- No fines, reservations, or member records.
- Dates are checked only for range, not for real calendar days.

## Troubleshooting

| Problem | Likely cause | Fix |
|---------|--------------|-----|
| `Please enter a number.` appears again and again | The input is not a number at the menu. | Type 1 to 7 at the menu prompt. |
| `Invalid date. Book not issued.` | The date is not three numbers, or is out of range. | Enter it as `DD MM YYYY`, for example `10 12 2026`. |
| `Book not found.` | No book has that ID. | Use option 2 to check the IDs in the library. |
| Title or author looks cut short | The text is longer than the field allows. | Use a shorter title or author. |

## Project files

```
library_management.c                    Source code
Library_Management_mini_project_report.md   Mini project report (Markdown)
Library_Management_mini_project_report.pdf  Mini project report (PDF)
README.md                               This file
```
