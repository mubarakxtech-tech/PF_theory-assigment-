/*
 * Course: Programming Fundamentals (CS-1002) - Fall 2026
 * University: FAST-NUCES, Karachi Campus
 * Assignment: PF-Assignment #2
 * File: Assign2/Q2/task_2.c
 * Student Name: Muhammad Mubarak Malik
 */

#include <stdio.h>

//  Calculates sum of proper divisors 
int sum_proper_divs(int x) {
    if (x <= 1) return 0;

    int sum = 1; // 1 is always a proper divisor for x > 1

    for (int i = 2; i * i <= x; i++) {
        if (x % i == 0) {
            sum += i;
            //  paired divisor if it's not a perfect square (i != x/i)
            if (i * i != x) {
                sum += (x / i);
            }
        }
    }
    return sum;
}

int main()
{
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    if (n < 1) {
        printf("Please enter a positive integer greater than 0.\n");
        return 0;
    } 

    printf("\nAmicable pairs up to %d:\n", n);
    int pair_count = 0;

    for (int a = 1; a <= n; a++) {
        int b = sum_proper_divs(a);

        // a < b avoids duplicates and self-pairs (like perfect numbers 6, 28)
        // b <= n ensures the second number is within range
        if (a < b && b <= n) {
            if (sum_proper_divs(b) == a) {
                printf("(%d, %d)\n", a, b);
                pair_count++;
            }
        }
    }

    if (pair_count > 0) {
        printf("\nTotal amicable pairs found: %d\n", pair_count);
    } else {
        printf("\nNo amicable pairs found up to %d.\n", n);
    }

    return 0;
}