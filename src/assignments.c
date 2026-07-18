#include "assignments.h"
#include "common.h"
#include "env_loader.h"
#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

void run_assignment_6_q8(void) {
    printf("\n--- Assignment 6 - Question 8: Grade Calculator ---\n");
    
    // Read grades securely (assuming standard range 0 to 100)
    float grade_exam1 = read_float_secure("Enter grade for Exam 1 (0-100): ", 0.0f, 100.0f);
    float grade_exam2 = read_float_secure("Enter grade for Exam 2 (0-100): ", 0.0f, 100.0f);
    float grade_exam3 = read_float_secure("Enter grade for Exam 3 (0-100): ", 0.0f, 100.0f);

    // Compute weighted average
    float total_grade = (0.30f * grade_exam1) + (0.30f * grade_exam2) + (0.40f * grade_exam3);

    printf("Total Grade (Weighted): %.2f / 100.00\n", total_grade);
}

void run_assignment_6_q9(void) {
    printf("\n--- Assignment 6 - Question 9: Projectile Motion Calculator ---\n");
    
    // Load gravity constant from environment variable, default to 32.17 fps^2
    double g = env_get_double("GRAVITY_CONSTANT", 32.17);
    printf("[Config] Gravity constant (g) set to: %.4f ft/s^2\n", g);

    float theta_deg = read_float_secure("Enter the Theta angle in degrees (-360 to 360): ", -360.0f, 360.0f);
    float velocity = read_float_secure("Enter the Velocity (ft/s, >= 0): ", 0.0f, 100000.0f);
    float distance = read_float_secure("Enter the Distance (ft, >= 0): ", 0.0f, 100000.0f);

    // Convert degrees to radians for standard C math library functions
    double theta_rad = (double)theta_deg * M_PI / 180.0;

    double denom = (double)velocity * cos(theta_rad);
    if (fabs(denom) < 1e-9) {
        printf("[Error] Cannot calculate projectile motion: velocity is zero or theta results in no horizontal velocity component (cos(theta) = 0).\n");
        return;
    }

    double time = (double)distance / denom;
    if (time < 0) {
        printf("[Error] Calculated time is negative (%.4f s). Check angle and direction.\n", time);
        return;
    }

    double height = ((double)velocity * sin(theta_rad) * time) - ((g * time * time) / 2.0);

    printf("Result Details:\n");
    printf("  - Time to reach distance: %.4f seconds\n", time);
    printf("  - Height at distance:     %.4f feet\n", height);
}

void run_assignment_7_q4(void) {
    printf("\n--- Assignment 7 - Question 4: Daily Hazard Index Classifier ---\n");
    
    float index = read_float_secure("Please enter the daily hazard index (>= 0): ", 0.0f, 1000.0f);

    printf("Classification: ");
    if (index < 100.0f) {
        printf("Healthful\n");
    } else if (index >= 100.0f && index < 200.0f) {
        printf("Unhealthful\n");
    } else if (index >= 200.0f && index < 275.0f) {
        printf("First stage alert situations\n");
    } else {
        printf("Second stage alert situations\n");
    }
}

void run_assignment_7_q6(void) {
    printf("\n--- Assignment 7 - Question 6: Richter Scale Damage Estimator ---\n");
    
    // Richter scale ranges from 0 to 10+
    float n = read_float_secure("Enter the Richter scale magnitude (0.0 to 12.0): ", 0.0f, 12.0f);

    printf("Earthquake severity details: ");
    if (n < 5.0f) {
        printf("Little or no damage\n");
    } else if (n >= 5.0f && n < 5.5f) {
        printf("Some damage\n");
    } else if (n >= 5.5f && n < 6.5f) {
        printf("Serious damage\n");
    } else if (n >= 6.5f && n < 7.5f) {
        printf("Disaster\n");
    } else {
        printf("Catastrophe\n");
    }
}

void run_assignment_8_q7(void) {
    printf("\n--- Assignment 8 - Question 7: Multiples Printer ---\n");
    
    int x = read_int_secure("Enter divisor value x (positive or negative, non-zero): ", -1000000, 1000000);
    while (x == 0) {
        printf("[Error] Divisor x cannot be zero (prevents Division by Zero crashes).\n");
        x = read_int_secure("Enter divisor value x (non-zero): ", -1000000, 1000000);
    }
    
    int max_limit = env_get_int("MAX_MULTIPLES_LIMIT", 1000000);
    int y = read_int_secure("Enter upper limit range y: ", 1, max_limit);

    printf("Multiples of %d up to %d:\n", x, y);
    int found = 0;
    for (int i = 1; i <= y; i++) {
        if (i % x == 0) {
            printf("%d ", i);
            found = 1;
        }
    }
    if (!found) {
        printf("No multiples found in this range.");
    }
    printf("\n");
}

void run_assignment_8_q9(void) {
    printf("\n--- Assignment 8 - Question 9: Factorial Calculator ---\n");
    
    int max_input = env_get_int("MAX_FACTORIAL_INPUT", 20);
    if (max_input > 20) {
        // Enforce safety limits since 21! overflows unsigned long long
        max_input = 20;
    }

    printf("[Safety Limit] Capped at %d! to prevent integer overflow.\n", max_input);
    int x = read_int_secure("Input the number (0 to safety limit): ", 0, max_input);

    unsigned long long f = 1;
    for (int i = 1; i <= x; i++) {
        f *= i;
    }

    printf("Factorial of %d (%d!) is: %llu\n", x, x, f);
}
