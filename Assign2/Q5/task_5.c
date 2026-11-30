/*
 * Course: Programming Fundamentals (CS-1002) - Fall 2026
 * University: FAST-NUCES, Karachi Campus
 * Assignment: PF-Assignment #2
 * File: Assign2/Q5/q5_library.c
 * Student Name: Muhammad Mubarak Malik
 * Description: University Library Management System with menu-driven operations.
 */

#include <stdio.h>
#include <string.h>

#define TOTAL_BOOKS 5
#define MAX_BORROW 3

// Requirement 1: Display Menu Options
void displayMenu() {
    printf("\n========================================\n");
    printf("     UNIVERSITY LIBRARY MANAGEMENT      \n");
    printf("========================================\n");
    printf("1. Member Registration\n");
    printf("2. Display Available Books\n");
    printf("3. Borrow a Book\n");
    printf("4. Return a Book\n");
    printf("5. Display Member Record\n");
    printf("6. Exit\n");
    printf("Enter your choice (1-6): ");
}

// Requirement 2: Register Member
void registerMember(char name[], int *studentID, int *memberType) {
    printf("\n--- MEMBER REGISTRATION ---\n");
    printf("Enter Member Name: ");
    getchar(); // Clear leftover newline
    fgets(name, 50, stdin);
    // Remove trailing newline character from fgets
    name[strcspn(name, "\n")] = 0;

    printf("Enter Student/Faculty ID: ");
    scanf("%d", studentID);

    do {
        printf("Select Membership Type (1 = Student [14 Days], 2 = Faculty [30 Days]): ");
        scanf("%d", memberType);
        if (*memberType != 1 && *memberType != 2) {
            printf("Invalid selection! Please enter 1 for Student or 2 for Faculty.\n");
        }
    } while (*memberType != 1 && *memberType != 2);

    printf("Registration successful for %s!\n", name);
}

// Requirement 3: Display Available Books in Tabular Format
void displayBooks(int bookIDs[], char bookTitles[][50], int availableCopies[], int totalBooks) {
    printf("\n===========================================================\n");
    printf(" ID     %-30s Available Copies\n", "Book Title");
    printf("===========================================================\n");
    for (int i = 0; i < totalBooks; i++) {
        printf(" %-6d %-30s %d\n", bookIDs[i], bookTitles[i], availableCopies[i]);
    }
    printf("===========================================================\n");
}

// Requirement 4: Borrow a Book
void borrowBook(int bookIDs[], char bookTitles[][50], int availableCopies[], int totalBooks, 
                int borrowedBookIDs[], int *borrowedCount, int memberType) {
    if (*borrowedCount >= MAX_BORROW) {
        printf("\nBorrowing Failed: Maximum limit of %d books reached.\n", MAX_BORROW);
        return;
    }

    int targetID;
    printf("\nEnter Book ID to borrow: ");
    scanf("%d", &targetID);

    int bookIndex = -1;
    for (int i = 0; i < totalBooks; i++) {
        if (bookIDs[i] == targetID) {
            bookIndex = i;
            break;
        }
    }

    if (bookIndex == -1) {
        printf("Error: Book ID %d does not exist in inventory.\n", targetID);
        return;
    }

    if (availableCopies[bookIndex] <= 0) {
        printf("Error: No copies of '%s' are currently available.\n", bookTitles[bookIndex]);
        return;
    }

    // Process valid borrowing
    borrowedBookIDs[*borrowedCount] = targetID;
    (*borrowedCount)++;
    availableCopies[bookIndex]--;

    printf("Success: You have borrowed '%s' (ID: %d).\n", bookTitles[bookIndex], targetID);
    printf("Current borrowed books count: %d/%d\n", *borrowedCount, MAX_BORROW);
}

// Requirement 5: Return a Book
float returnBook(int bookIDs[], int availableCopies[], int totalBooks, 
                 int borrowedBookIDs[], int *borrowedCount, int memberType, float *totalFine) {
    if (*borrowedCount == 0) {
        printf("\nError: You currently have no borrowed books to return.\n");
        return 0.0f;
    }

    int targetID;
    printf("\nEnter Book ID to return: ");
    scanf("%d", &targetID);

    int borrowedIndex = -1;
    for (int i = 0; i < *borrowedCount; i++) {
        if (borrowedBookIDs[i] == targetID) {
            borrowedIndex = i;
            break;
        }
    }

    if (borrowedIndex == -1) {
        printf("Error: Book ID %d is not in your list of borrowed books.\n", targetID);
        return 0.0f;
    }

    int daysKept;
    do {
        printf("Enter actual number of days the book was kept: ");
        scanf("%d", &daysKept);
        if (daysKept <= 0) {
            printf("Invalid days entered. Must be a positive integer.\n");
        }
    } while (daysKept <= 0);

    // Calculate fine rules
    int allowedDays = (memberType == 1) ? 14 : 30;
    float ratePerDay = (memberType == 1) ? 20.0f : 10.0f;
    float rawFine = 0.0f;

    if (daysKept > allowedDays) {
        int extraDays = daysKept - allowedDays;
        rawFine = extraDays * ratePerDay;
    }

    float finePayable = rawFine;
    if (rawFine > 0.0f) {
        char promoCode[20];
        printf("Late Return Detected (%d days kept vs %d days allowed).\n", daysKept, allowedDays);
        printf("Standard Late Fine: Rs. %.2f\n", rawFine);
        printf("Enter Membership Code for Waiver (or press Enter to skip): ");
        getchar(); // Clear newline
        fgets(promoCode, 20, stdin);
        promoCode[strcspn(promoCode, "\n")] = 0;

        if (strcmp(promoCode, "LIB2026") == 0) {
            finePayable = rawFine * 0.50f;
            printf("Code Valid! 50%% Waiver applied. Fine Payable: Rs. %.2f\n", finePayable);
        } else {
            printf("Invalid Code. No waiver applied. Fine Payable: Rs. %.2f\n", finePayable);
        }
    } else {
        printf("Book returned on time! No late fine charged.\n");
    }

    // Update inventory stock
    for (int i = 0; i < totalBooks; i++) {
        if (bookIDs[i] == targetID) {
            availableCopies[i]++;
            break;
        }
    }

    // Shift array elements left to remove returned book from borrowing list
    for (int i = borrowedIndex; i < *borrowedCount - 1; i++) {
        borrowedBookIDs[i] = borrowedBookIDs[i + 1];
    }
    (*borrowedCount)--;

    *totalFine += rawFine; // Accumulate un-waived fine total
    return finePayable;
}

// Requirement 6: Display Member Record
void displayMemberRecord(char name[], int studentID, int memberType, 
                         int borrowedBookIDs[], int borrowedCount, float totalFine, float fineAfterWaiver) {
    printf("\n========================================\n");
    printf("         MEMBER PROFILE & RECORD        \n");
    printf("========================================\n");
    printf("Member Name:           %s\n", name[0] != '\0' ? name : "Not Registered");
    printf("Student/Faculty ID:    %d\n", studentID);
    printf("Membership Type:       %s\n", memberType == 1 ? "Student (14 Days)" : 
                                         (memberType == 2 ? "Faculty (30 Days)" : "N/A"));
    printf("Currently Borrowed:    %d/%d books\n", borrowedCount, MAX_BORROW);
    
    printf("Borrowed Book IDs:     ");
    if (borrowedCount == 0) {
        printf("None\n");
    } else {
        for (int i = 0; i < borrowedCount; i++) {
            printf("[%d] ", borrowedBookIDs[i]);
        }
        printf("\n");
    }

    printf("Total Fine (Before Waiver): Rs. %.2f\n", totalFine);
    printf("Final Fine Payable:         Rs. %.2f\n", fineAfterWaiver);
    printf("========================================\n");
}

// Requirement 7: Main Function
int main() {
    // Inventory Data Initialization
    int bookIDs[TOTAL_BOOKS] = {101, 102, 103, 104, 105};
    char bookTitles[TOTAL_BOOKS][50] = {
        "Programming Fundamentals",
        "Data Structures & Algo",
        "Discrete Mathematics",
        "Digital Logic Design",
        "Linear Algebra"
    };
    int availableCopies[TOTAL_BOOKS] = {3, 2, 4, 1, 5};

    // Member Record Variables
    char memberName[50] = "";
    int studentID = 0;
    int memberType = 0; // 1 = Student, 2 = Faculty
    int borrowedBookIDs[MAX_BORROW];
    int borrowedCount = 0;

    // Fine Counters
    float totalFineBeforeWaiver = 0.0f;
    float cumulativeFinePayable = 0.0f;

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                registerMember(memberName, &studentID, &memberType);
                break;

            case 2:
                displayBooks(bookIDs, bookTitles, availableCopies, TOTAL_BOOKS);
                break;

            case 3:
                if (memberType == 0) {
                    printf("\nError: Please register first (Option 1) before borrowing books.\n");
                } else {
                    borrowBook(bookIDs, bookTitles, availableCopies, TOTAL_BOOKS, 
                               borrowedBookIDs, &borrowedCount, memberType);
                }
                break;

            case 4:
                if (memberType == 0) {
                    printf("\nError: Please register first (Option 1) before returning books.\n");
                } else {
                    float currentPayable = returnBook(bookIDs, availableCopies, TOTAL_BOOKS, 
                                                     borrowedBookIDs, &borrowedCount, memberType, 
                                                     &totalFineBeforeWaiver);
                    cumulativeFinePayable += currentPayable;
                }
                break;

            case 5:
                displayMemberRecord(memberName, studentID, memberType, 
                                    borrowedBookIDs, borrowedCount, 
                                    totalFineBeforeWaiver, cumulativeFinePayable);
                break;

            case 6:
                printf("\nExiting Library Management System. Have a great day!\n");
                break;

            default:
                printf("\nInvalid choice! Please select a menu option between 1 and 6.\n");
        }
    } while (choice != 6);

    return 0;
}