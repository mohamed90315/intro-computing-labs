#include "gpa.h"
#include "common.h"
#include "env_loader.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

float grade_to_points(const char* grade_str) {
    // Convert to uppercase for comparison to ensure case-insensitivity
    char clean_grade[8];
    size_t i = 0;
    for (; grade_str[i] && i < sizeof(clean_grade) - 1; i++) {
        clean_grade[i] = (char)toupper((unsigned char)grade_str[i]);
    }
    clean_grade[i] = '\0';

    if (strcmp(clean_grade, "A+") == 0) return 4.00f;
    if (strcmp(clean_grade, "A") == 0)  return 3.83f;
    if (strcmp(clean_grade, "A-") == 0) return 3.66f;
    if (strcmp(clean_grade, "B+") == 0) return 3.33f;
    if (strcmp(clean_grade, "B") == 0)  return 3.00f;
    if (strcmp(clean_grade, "B-") == 0) return 2.66f;
    if (strcmp(clean_grade, "C+") == 0) return 2.33f;
    if (strcmp(clean_grade, "C") == 0)  return 2.00f;
    if (strcmp(clean_grade, "C-") == 0) return 1.66f;
    if (strcmp(clean_grade, "D+") == 0) return 1.33f;
    if (strcmp(clean_grade, "D") == 0)  return 1.00f;
    if (strcmp(clean_grade, "F") == 0)  return 0.00f;

    return -1.00f; // Return -1 to represent invalid grade input
}

float calculate_gpa(float total_weighted_points, float total_credits) {
    if (total_credits <= 0.0f) {
        return 0.0f;
    }
    return total_weighted_points / total_credits;
}

void run_final_project_gpa(void) {
    printf("\n--- Final Project - GPA Calculator ---\n");

    // Load maximum courses limit from configuration
    int max_courses = env_get_int("MAX_COURSES", 50);
    int number_of_courses = read_int_secure("Enter the number of courses (1 to max limit): ", 1, max_courses);

    float total_weighted_points = 0.0f;
    float total_credits = 0.0f;
    float default_credit = (float)env_get_double("DEFAULT_CREDIT_HOURS", 3.0);

    for (int i = 1; i <= number_of_courses; i++) {
        char grade_str[16];
        float grade_points = -1.0f;

        printf("\n[Course %d of %d]\n", i, number_of_courses);
        while (grade_points < 0.0f) {
            read_string_secure("  Enter the letter grade of the course (e.g. A+, B-, F): ", grade_str, sizeof(grade_str));
            grade_points = grade_to_points(grade_str);
            if (grade_points < 0.0f) {
                printf("  [Error] Invalid letter grade '%s'. Please try again.\n", grade_str);
            }
        }

        // Ask for credit hours, with the default suggested
        char prompt_msg[128];
        snprintf(prompt_msg, sizeof(prompt_msg), "  Enter credit hours for this course (1.0 to 6.0, default %.1f): ", default_credit);
        float credit_hours = read_float_secure(prompt_msg, 1.0f, 6.0f);

        total_weighted_points += (grade_points * credit_hours);
        total_credits += credit_hours;
    }

    float GPA = calculate_gpa(total_weighted_points, total_credits);

    printf("\n========================================\n");
    printf("Result:\n");
    printf("  - Total Courses:      %d\n", number_of_courses);
    printf("  - Total Credit Hours: %.2f\n", total_credits);
    printf("  - Cumulative GPA:     %.2f\n", GPA);
    printf("========================================\n");
}
