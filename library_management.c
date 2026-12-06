#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LEN 50
#define NAME_LEN 40

struct Book {
    int id;
    char title[TITLE_LEN];
    char author[NAME_LEN];
    int issued;                 /* 0 = on shelf, 1 = issued */
    char borrower[NAME_LEN];
    int due_day, due_month, due_year;
};

/* Converts a date into a number so that dates can be compared directly. */
int dateValue(int d, int m, int y) {
    return y * 10000 + m * 100 + d;
}

int isValidDate(int d, int m, int y) {
    return y > 0 && m >= 1 && m <= 12 && d >= 1 && d <= 31;
}

/* Returns the index of the book with this ID, or -1 if there is none. */
int findBook(const struct Book b[], int n, int id) {
    for (int i = 0; i < n; i++) {
        if (b[i].id == id) return i;
    }
    return -1;
}

/* Removes any leftover characters, including the newline, from the input. */
void flushInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* Reads a full line with fgets and removes the trailing newline. */
void readLine(char s[], int size) {
    fgets(s, size, stdin);
    s[strcspn(s, "\n")] = '\0';
}

/* Reads a book ID. Returns 1 on success, 0 if the input was not a number. */
int readID(int *id) {
    if (scanf("%d", id) != 1) {
        flushInput();
        printf("Invalid ID. Please enter a number.\n");
        return 0;
    }
    flushInput();
    return 1;
}

void addBook(struct Book b[], int *n) {
    if (*n >= MAX_BOOKS) {
        printf("Library is full!\n");
        return;
    }

    struct Book nb;
    printf("Enter book ID: ");
    if (!readID(&nb.id)) return;

    if (findBook(b, *n, nb.id) != -1) {
        printf("A book with ID %d already exists.\n", nb.id);
        return;
    }

    printf("Enter title: ");
    readLine(nb.title, TITLE_LEN);
    printf("Enter author: ");
    readLine(nb.author, NAME_LEN);

    nb.issued = 0;
    nb.borrower[0] = '\0';
    nb.due_day = nb.due_month = nb.due_year = 0;

    b[*n] = nb;
    (*n)++;
    printf("Book added successfully.\n");
}

void viewBooks(const struct Book b[], int n) {
    if (n == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\n%-6s %-25s %-20s %-10s\n", "ID", "Title", "Author", "Status");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%-6d %-25s %-20s %-10s\n",
               b[i].id, b[i].title, b[i].author,
               b[i].issued ? "Issued" : "Available");
    }
}

void searchBook(const struct Book b[], int n) {
    int id;
    printf("Enter book ID to search: ");
    if (!readID(&id)) return;

    int i = findBook(b, n, id);
    if (i == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Title:  %s\n", b[i].title);
    printf("Author: %s\n", b[i].author);
    if (b[i].issued) {
        printf("Status: Issued to %s, due %02d-%02d-%04d\n",
               b[i].borrower, b[i].due_day, b[i].due_month, b[i].due_year);
    } else {
        printf("Status: Available\n");
    }
}

void issueBook(struct Book b[], int n) {
    int id;
    printf("Enter book ID to issue: ");
    if (!readID(&id)) return;

    int i = findBook(b, n, id);
    if (i == -1) {
        printf("Book not found.\n");
        return;
    }
    if (b[i].issued) {
        printf("This book is already issued to %s.\n", b[i].borrower);
        return;
    }

    char name[NAME_LEN];
    printf("Enter borrower name: ");
    readLine(name, NAME_LEN);

    int d, m, y;
    printf("Enter due date (DD MM YYYY): ");
    if (scanf("%d %d %d", &d, &m, &y) != 3 || !isValidDate(d, m, y)) {
        flushInput();
        printf("Invalid date. Book not issued.\n");
        return;
    }
    flushInput();

    strcpy(b[i].borrower, name);
    b[i].due_day = d;
    b[i].due_month = m;
    b[i].due_year = y;
    b[i].issued = 1;
    printf("Book issued successfully.\n");
}

void returnBook(struct Book b[], int n) {
    int id;
    printf("Enter book ID to return: ");
    if (!readID(&id)) return;

    int i = findBook(b, n, id);
    if (i == -1) {
        printf("Book not found.\n");
        return;
    }
    if (!b[i].issued) {
        printf("This book is not currently issued.\n");
        return;
    }

    b[i].issued = 0;
    b[i].borrower[0] = '\0';
    printf("Book returned successfully.\n");
}

void checkOverdue(const struct Book b[], int n) {
    int d, m, y;
    printf("Enter today's date (DD MM YYYY): ");
    if (scanf("%d %d %d", &d, &m, &y) != 3 || !isValidDate(d, m, y)) {
        flushInput();
        printf("Invalid date.\n");
        return;
    }
    flushInput();

    int today = dateValue(d, m, y);
    int count = 0;

    printf("\n--- OVERDUE BOOKS ---\n");
    for (int i = 0; i < n; i++) {
        int due = dateValue(b[i].due_day, b[i].due_month, b[i].due_year);
        if (b[i].issued && due < today) {
            printf("%s (borrowed by %s, due %02d-%02d-%04d)\n",
                   b[i].title, b[i].borrower,
                   b[i].due_day, b[i].due_month, b[i].due_year);
            count++;
        }
    }

    if (count == 0) {
        printf("No overdue books.\n");
    } else {
        printf("Total overdue: %d\n", count);
    }
}

int main(void) {
    struct Book books[MAX_BOOKS];
    int count = 0;
    int choice = 0;

    do {
        printf("\n=== LIBRARY MANAGEMENT SYSTEM ===\n");
        printf("1. Add book\n");
        printf("2. View all books\n");
        printf("3. Search book\n");
        printf("4. Issue book\n");
        printf("5. Return book\n");
        printf("6. Check overdue books\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        int result = scanf("%d", &choice);
        if (result == EOF) {
            printf("\nNo more input. Exiting.\n");
            break;
        }
        if (result != 1) {
            printf("Please enter a number.\n");
            flushInput();
            choice = 0;
            continue;
        }
        flushInput();

        switch (choice) {
            case 1: addBook(books, &count); break;
            case 2: viewBooks(books, count); break;
            case 3: searchBook(books, count); break;
            case 4: issueBook(books, count); break;
            case 5: returnBook(books, count); break;
            case 6: checkOverdue(books, count); break;
            case 7: printf("Exiting Library Management System. Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 7);

    return 0;
}
