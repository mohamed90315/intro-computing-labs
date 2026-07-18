#include <stdio.h>
#include <stdlib.h>
#include "common.h"
#include "env_loader.h"
#include "assignments.h"
#include "gpa.h"

void print_menu(void) {
    printf("\n==================================================\n");
    printf("        Introduction to Computing Dashboard\n");
    printf("==================================================\n");
    printf("1. Assignment 6 - Grade Calculator\n");
    printf("2. Assignment 6 - Projectile Motion Calculator\n");
    printf("3. Assignment 7 - Daily Hazard Index Classifier\n");
    printf("4. Assignment 7 - Richter Scale Damage Estimator\n");
    printf("5. Assignment 8 - Multiples Printer\n");
    printf("6. Assignment 8 - Factorial Calculator\n");
    printf("7. Final Project - GPA Calculator\n");
    printf("8. Exit\n");
    printf("==================================================\n");
}

int main(void) {
    // Attempt to load configurations from .env file
    if (env_load(".env")) {
        printf("[System] Successfully loaded configuration parameters from '.env'.\n");
    } else {
        printf("[System] Warning: '.env' file not found or failed to load. Using built-in default values.\n");
    }

    int choice = 0;
    while (choice != 8) {
        print_menu();
        choice = read_int_secure("Enter choice (1-8): ", 1, 8);
        
        switch (choice) {
            case 1:
                run_assignment_6_q8();
                break;
            case 2:
                run_assignment_6_q9();
                break;
            case 3:
                run_assignment_7_q4();
                break;
            case 4:
                run_assignment_7_q6();
                break;
            case 5:
                run_assignment_8_q7();
                break;
            case 6:
                run_assignment_8_q9();
                break;
            case 7:
                run_final_project_gpa();
                break;
            case 8:
                printf("\nExiting program. Goodbye!\n");
                break;
            default:
                printf("[Error] Invalid choice.\n");
                break;
        }
        
        if (choice != 8) {
            printf("\nPress Enter to return to the menu...");
            // Consume the newline or wait for keypress
            // flush_input_buffer() is already called after reading the int, but let's pause.
            getchar(); 
        }
    }

    // Clean up allocated env loader memory
    env_free();
    return 0;
}
