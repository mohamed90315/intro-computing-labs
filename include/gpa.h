#ifndef GPA_H
#define GPA_H

/**
 * Runs the Final Project: GPA Calculator.
 * Securely calculates weighted GPA based on course grades and credit hours.
 */
void run_final_project_gpa(void);

/**
 * Helper to calculate GPA.
 * 
 * @param total_weighted_points Sum of (grade_point * credit_hours) for all courses.
 * @param total_credits Sum of credit_hours for all courses.
 * @return Weighted GPA, or 0.0 if total_credits is 0.
 */
float calculate_gpa(float total_weighted_points, float total_credits);

/**
 * Maps a letter grade string (e.g. "A+", "B-") to its GPA numerical equivalent.
 * 
 * @param grade_str Null-terminated letter grade.
 * @return GPA point value (0.0 to 4.0), or -1.0 if invalid.
 */
float grade_to_points(const char* grade_str);

#endif /* GPA_H */
