/*
 * Course: Programming Fundamentals (CS-1002) - Fall 2026
 * University: FAST-NUCES, Karachi Campus
 * Assignment: PF-Assignment #2
 * File: Assign2/Q4/q4_bakery.c
 * Student Name: Muhammad Mubarak Malik
 * Description: Bakery Festival Sales Management System using arrays & functions.
 */

#include <stdio.h>

// Function 1: Inputs and validates festival duration (1-7)
int getValidDays() {
    int days;
    do {
        printf("Enter the number of festival days (1-7): ");
        scanf("%d", &days);
        if (days < 1 || days > 7) {
            printf("Invalid input. Please enter a value between 1 and 7.\n");
        }
    } while (days < 1 || days > 7);
    
    return days;
}

// Function 2: Processes orders for a single day and returns total sales
float calculateDailySales(int dayNumber) {
    int numOrders;
    float amount, totalSales = 0.0f, highestOrder = 0.0f;

    printf("\n--- DAY %d ORDER PROCESSING ---\n", dayNumber);
    printf("Enter number of customer orders received: ");
    scanf("%d", &numOrders);

    for (int i = 1; i <= numOrders; i++) {
        do {
            printf("  Enter amount for order %d (Rs.): ", i);
            scanf("%f", &amount);
            if (amount <= 0) {
                printf("  Invalid amount! Order amount must be greater than 0.\n");
            }
        } while (amount <= 0);

        totalSales += amount;
        if (amount > highestOrder) {
            highestOrder = amount;
        }
    }

    float avgOrder = totalSales / numOrders;

    printf("\nDay %d Summary:\n", dayNumber);
    printf("  Total Sales:          Rs. %.2f\n", totalSales);
    printf("  Average Order Amount: Rs. %.2f\n", avgOrder);
    printf("  Highest Order Amount: Rs. %.2f\n", highestOrder);

    return totalSales;
}

// Function 3: Returns 1-based day number with the highest sales (earliest on tie)
int findHighestSalesDay(float dailySales[], int numberOfDays) {
    float maxSales = dailySales[0];
    int bestDayIndex = 0;

    for (int i = 1; i < numberOfDays; i++) {
        if (dailySales[i] > maxSales) { // '>' keeps the earliest day on tie
            maxSales = dailySales[i];
            bestDayIndex = i;
        }
    }

    return bestDayIndex + 1; // 1-based day index
}

// Function 4: Displays asterisk bar chart for daily sales
void displayBarChart(float dailySales[], int numberOfDays) {
    printf("\n========================================\n");
    printf("         DAILY SALES BAR CHART          \n");
    printf("========================================\n");
    for (int i = 0; i < numberOfDays; i++) {
        int asterisks = (int)(dailySales[i] / 100.0f);
        
        printf("Day %d (Rs. %7.2f) | ", i + 1, dailySales[i]);
        for (int j = 0; j < asterisks; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    float dailySales[7]; // Array bounds scaled to max 7 days
    float overallFestivalSales = 0.0f;

    // 1. Get validated duration
    int numberOfDays = getValidDays();

    // 2. Process daily orders & store totals
    for (int i = 0; i < numberOfDays; i++) {
        dailySales[i] = calculateDailySales(i + 1);
        overallFestivalSales += dailySales[i];
    }

    // 3. Overall Festival Summary
    int bestDay = findHighestSalesDay(dailySales, numberOfDays);

    printf("\n========================================\n");
    printf("        FESTIVAL OVERALL SUMMARY        \n");
    printf("========================================\n");
    printf("Total Festival Sales: Rs. %.2f\n", overallFestivalSales);
    printf("Highest Sales Day:    Day %d (Rs. %.2f)\n", bestDay, dailySales[bestDay - 1]);

    // 4. Bar Chart Generation
    displayBarChart(dailySales, numberOfDays);

    return 0;
}