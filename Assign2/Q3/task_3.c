/*
 * Course: Programming Fundamentals (CS-1002) - Fall 2026
 * University: FAST-NUCES, Karachi Campus
 * Assignment: PF-Assignment #2
 * File: Assign2/Q3/task_3.c
 * Student Name: Muhammad Mubarak Malik
 * Description: Greenhouse Temperature Monitoring System using 2D arrays & functions.
 */
#include<stdio.h>
#define MAX_sensors 100
#define MAX_hours 100
//function for temprature input
void input_temperatures(float temperatures[MAX_sensors][MAX_hours], int sensors, int hours) {
    for (int i = 0; i < sensors; i++) {
        printf("Enter temperatures for sensor %d:\n", i + 1);
        for (int j = 0; j < hours; j++) {
            printf("Hour %d: ", j + 1);
            scanf("%f", &temperatures[i][j]);
        }
    }
}
//function for individual sensor report
void analyze_sensor(float sensor_data[], int num_hours, int sensor_id)
{
    float sum = 0.0;
    float highest = sensor_data[0];
    float lowest = sensor_data[0];
    int critical_count = 0;
    int warning_count = 0;
    int current_streak = 0;
    int max_streak = 0;
    for (int j = 0; j < num_hours; j++) {
        float temp = sensor_data[j];
        sum += temp;

        if (temp > highest) highest = temp;
        if (temp < lowest) lowest = temp;

        // Critical vs. Warning classification
        if (temp >= 40.0) {
            critical_count++;
        } else if (temp >= 35.0 && temp <= 39.0) {
            warning_count++;
        }

        // Longest streak calculation (>= 35°C)
        if (temp >= 35.0) {
            current_streak++;
            if (current_streak > max_streak) {
                max_streak = current_streak;
            }
        } else {
            current_streak = 0; // Reset streak on reading < 35°C
        }
    }float average = sum / num_hours;
    // Print the analysis results
    printf("Sensor %d Analysis:\n", sensor_id);
    printf("Average Temperature: %.2f°C\n", average);
    printf("Highest Temperature: %.2f°C\n", highest);
    printf("Lowest Temperature: %.2f°C\n", lowest);
    printf("Critical Readings (>= 40°C): %d\n", critical_count);
    printf("Warning Readings (35-39°C): %d\n", warning_count);
    printf("Longest Streak of High Temperatures: %d hours\n", max_streak);
}
int find_highest_avg_sensor(float readings[MAX_sensors][MAX_hours], int num_sensors, int num_hours) {
    float max_avg = -9999.0;
    int best_sensor = 0;

    for (int i = 0; i < num_sensors; i++) {
        float sum = 0.0;
        for (int j = 0; j < num_hours; j++) {
            sum += readings[i][j];
        }
        float avg = sum / num_hours;
        if (avg > max_avg) {
            max_avg = avg;
            best_sensor = i;
        }
    }

    return best_sensor;
}
int main(){
    float readings[MAX_sensors][MAX_hours];
    int num_sensors, num_hours;

    printf("Enter number of sensors: ");
    scanf("%d", &num_sensors);
    printf("Enter number of hourly readings per sensor: ");
    scanf("%d", &num_hours);

    if (num_sensors <= 0 || num_hours <= 0) {
        printf("Invalid input. Sensor count and hour count must be at least 1.\n");
        return 0;
    }
    // 1. Input Data
    input_temperatures(readings, num_sensors, num_hours);

    // 2. Individual Reports
    for (int i = 0; i < num_sensors; i++) {
        // Pass row array `readings[i]` directly to analysis function
        analyze_sensor(readings[i], num_hours, i);
    }

    // 3. Final Report (Highest Average Sensor)
    int highest_avg_sensor_id = find_highest_avg_sensor(readings, num_sensors, num_hours);
    
    // Compute highest average value for display
    float highest_sum = 0.0;
    for (int j = 0; j < num_hours; j++) {
        highest_sum += readings[highest_avg_sensor_id][j];
    }
    float highest_avg = highest_sum / num_hours;
    printf("\n========================================\n");
    printf("              FINAL REPORT              \n");
    printf("========================================\n");
    printf("Sensor with Highest Average: Sensor %d\n", highest_avg_sensor_id);
    printf("Highest Average Temperature: %.2f°C\n", highest_avg);

    return 0;
}
