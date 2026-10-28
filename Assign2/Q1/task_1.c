/*
 * Course: Programming Fundamentals (CS-1002) - Fall 2026
 * University: FAST-NUCES, Karachi Campus
 * Assignment: PF-Assignment #2 - Cinema Hall Management
 * File: Assign2/Q1/q1_cinema_standard.c
 * Student Name: Muhammad Mubarak Malik
 */

#include <stdio.h>

int main() 
{
    int seats[100][100]; // Predefined maximum capacity 100x100
    int rows, cols, k;

    // 1. Input Seating Plan
    printf("Enter the number of rows: ");
    scanf("%d", &rows);
    printf("Enter the number of seats per row: ");
    scanf("%d", &cols);

    printf("Enter the seat status (0 for available, 1 for booked):\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &seats[i][j]);
        }
    }

    // 2. Display Initial Seating Arrangement
    printf("\n--- INITIAL SEATING ARRANGEMENT ---\n");
    printf("   ");
    for (int j = 0; j < cols; j++) {
        printf("%d ", j);
    }
    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("%d: ", i);
        for (int j = 0; j < cols; j++) {
            if (seats[i][j] == 0) {
                printf("_ ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }

    // 3. Seat Availability Report
    int total_free = 0;
    printf("\n--- SEAT AVAILABILITY REPORT ---\n");
    for (int i = 0; i < rows; i++) {
        int row_free = 0;
        for (int j = 0; j < cols; j++) {
            if (seats[i][j] == 0) {
                row_free++;
            }
        }
        printf("Row %d: %d available seats\n", i, row_free);
        total_free += row_free;
    }
    printf("Total available seats in hall: %d\n\n", total_free);

    // 4. Group Booking Input & Validation
    printf("Enter the number of customers (k) who want to sit together: ");
    scanf("%d", &k);

    if (k <= 0 || k > cols) {
        printf("Invalid group size. Must be between 1 and %d.\n", cols);
        return 0;
    }

    // 5. Middle-Out Search Rule
    int mid_row = rows / 2;
    int allocated_row = -1;
    int allocated_start_col = -1;
    int found = 0;

    // Search outwards from distance d = 0 to max possible row distance
    for (int d = 0; d < rows; d++) {
        int rows_to_check[2];
        int count = 0;

        if (d == 0) {
            rows_to_check[count++] = mid_row;
        } else {
            // Tie-breaker: Check smaller row index first if equidistant
            if (mid_row - d >= 0) {
                rows_to_check[count++] = mid_row - d;
            }
            if (mid_row + d < rows) {
                rows_to_check[count++] = mid_row + d;
            }
        }

        // Search each row at distance d
        for (int r_idx = 0; r_idx < count; r_idx++) {
            int current_row = rows_to_check[r_idx];
            int consecutive_free = 0;

            for (int j = 0; j < cols; j++) {
                if (seats[current_row][j] == 0) {
                    consecutive_free++;
                } else {
                    consecutive_free = 0; // Reset counter on booked seat
                }

                // First suitable block found
                if (consecutive_free == k) {
                    allocated_row = current_row;
                    allocated_start_col = j - k + 1; // Formula for starting column
                    found = 1;
                    break;
                }
            }
            if (found) break;
        }
        if (found) break;
    }

    // 6 & 7. Confirm Booking or Display Failure
    if (allocated_row != -1) {
        // Mark allocated seats as booked
        for (int j = allocated_start_col; j < allocated_start_col + k; j++) {
            seats[allocated_row][j] = 1;
        }

        printf("\nBooking Successful!");
        printf("\nGroup of %d seated in Row %d, Seats %d to %d\n", 
               k, allocated_row, allocated_start_col, allocated_start_col + k - 1);

        // Display updated seating plan
        printf("\n--- UPDATED SEATING ARRANGEMENT ---\n");
        printf("   ");
        for (int j = 0; j < cols; j++) {
            printf("%d ", j);
        }
        printf("\n");

        int remaining_free = 0;
        for (int i = 0; i < rows; i++) {
            printf("%d: ", i);
            for (int j = 0; j < cols; j++) {
                if (seats[i][j] == 0) {
                    printf("_ ");
                    remaining_free++;
                } else {
                    printf("X ");
                }
            }
            printf("\n");
        }
        printf("\nRemaining number of available seats: %d\n", remaining_free);

    } else {
        printf("\nBooking Unsuccessful: No row contains %d consecutive available seats.\n", k);
        printf("Seating plan remains unchanged.\n");
    }

    return 0;
}