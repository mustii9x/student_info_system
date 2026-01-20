/*
 * grade.h
 * Grade Management Header for Student Information System
 * 
 * This module provides functions for managing grades including:
 * - Recording and updating grades
 * - Calculating GPA
 * - Computing course statistics
 * - Generating grade distributions
 */

#ifndef GRADE_H
#define GRADE_H

#include "utils.h"
#include "student.h"
#include "course.h"
#include "enrollment.h"

/* Maximum number of grades the system can handle */
#define MAX_GRADES 10000

/* Grade structure definition */
typedef struct {
    int grade_id;                           /* Unique identifier */
    int enrollment_id;                      /* Reference to enrollment */
    int student_id;                         /* Reference to student */
    int course_id;                          /* Reference to course */
    char letter_grade[5];                   /* Letter grade (A, A-, B+, etc.) */
    double numeric_grade;                   /* Numeric grade (0-100) */
    char semester[MAX_SEMESTER_LENGTH];     /* Semester when grade received */
} Grade;

/* Grade list structure for managing all grades */
typedef struct {
    Grade *grades;                          /* Dynamic array of grades */
    int count;                              /* Current number of grades */
    int capacity;                           /* Allocated capacity */
} GradeList;

/* Course statistics structure */
typedef struct {
    int course_id;
    char semester[MAX_SEMESTER_LENGTH];
    int count;
    double average;
    double min;
    double max;
    double std_dev;
    int grade_distribution[12];  /* A, A-, B+, B, B-, C+, C, C-, D+, D, D-, F */
} CourseStats;

/* ============================================
 * Grade List Management Functions
 * ============================================ */

/*
 * Initializes the grade list
 * Allocates initial memory for grades array
 * 
 * @param list - Pointer to GradeList to initialize
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int grade_list_init(GradeList *list);

/*
 * Frees all memory used by the grade list
 * 
 * @param list - Pointer to GradeList to free
 */
void grade_list_free(GradeList *list);

/*
 * Expands the grade list capacity if needed
 * 
 * @param list - Pointer to GradeList
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int grade_list_expand(GradeList *list);

/* ============================================
 * Core Grade Operations
 * ============================================ */

/*
 * Records a grade for a student in a course
 * 
 * @param grades - Pointer to GradeList
 * @param enrollments - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param semester - Semester code
 * @param letter_grade - Letter grade
 * @param numeric_grade - Numeric grade (0-100)
 * @return SUCCESS or error code
 */
int record_grade(GradeList *grades, EnrollmentList *enrollments,
                 int student_id, int course_id, const char *semester,
                 const char *letter_grade, double numeric_grade);

/*
 * Updates an existing grade
 * 
 * @param list - Pointer to GradeList
 * @param grade_id - ID of grade to update
 * @param letter_grade - New letter grade
 * @param numeric_grade - New numeric grade
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int update_grade(GradeList *list, int grade_id, const char *letter_grade,
                 double numeric_grade);

/*
 * Deletes a grade record
 * 
 * @param list - Pointer to GradeList
 * @param grade_id - ID of grade to delete
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int delete_grade(GradeList *list, int grade_id);

/* ============================================
 * GPA Calculation Functions
 * ============================================ */

/*
 * Calculates a student's GPA
 * 
 * @param grades - Pointer to GradeList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 * @return Calculated GPA or -1.0 on error
 */
double calculate_student_gpa(GradeList *grades, CourseList *courses,
                             int student_id);

/*
 * Calculates a student's GPA for a specific semester
 * 
 * @param grades - Pointer to GradeList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 * @param semester - Semester code
 * @return Calculated GPA or -1.0 on error
 */
double calculate_semester_gpa(GradeList *grades, CourseList *courses,
                              int student_id, const char *semester);

/*
 * Updates a student's GPA in the student list
 * 
 * @param grades - Pointer to GradeList
 * @param courses - Pointer to CourseList
 * @param students - Pointer to StudentList
 * @param student_id - ID of student
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int recalculate_student_gpa(GradeList *grades, CourseList *courses,
                            StudentList *students, int student_id);

/* ============================================
 * Course Statistics Functions
 * ============================================ */

/*
 * Calculates statistics for a course
 * 
 * @param grades - Pointer to GradeList
 * @param course_id - ID of course
 * @param semester - Semester code (or NULL for all semesters)
 * @param stats - Pointer to CourseStats to fill
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int calculate_course_stats(GradeList *grades, int course_id,
                           const char *semester, CourseStats *stats);

/*
 * Gets grade distribution for a course
 * 
 * @param grades - Pointer to GradeList
 * @param course_id - ID of course
 * @param semester - Semester code (or NULL for all semesters)
 * @param distribution - Array of 12 ints for each grade category
 * @return Total number of grades
 */
int get_grade_distribution(GradeList *grades, int course_id,
                           const char *semester, int *distribution);

/* ============================================
 * Search Functions
 * ============================================ */

/*
 * Finds a grade by ID
 * 
 * @param list - Pointer to GradeList
 * @param grade_id - ID to search for
 * @return Pointer to Grade if found, NULL otherwise
 */
Grade *find_grade_by_id(GradeList *list, int grade_id);

/*
 * Finds grades for a student
 * 
 * @param list - Pointer to GradeList
 * @param student_id - ID of student
 * @param results - Array to store matching grades
 * @param max_results - Maximum number of results to return
 * @return Number of grades found
 */
int find_grades_by_student(GradeList *list, int student_id,
                           Grade **results, int max_results);

/*
 * Finds grades for a course
 * 
 * @param list - Pointer to GradeList
 * @param course_id - ID of course
 * @param results - Array to store matching grades
 * @param max_results - Maximum number of results to return
 * @return Number of grades found
 */
int find_grades_by_course(GradeList *list, int course_id,
                          Grade **results, int max_results);

/*
 * Finds grades by semester
 * 
 * @param list - Pointer to GradeList
 * @param semester - Semester code
 * @param results - Array to store matching grades
 * @param max_results - Maximum number of results to return
 * @return Number of grades found
 */
int find_grades_by_semester(GradeList *list, const char *semester,
                            Grade **results, int max_results);

/*
 * Finds a specific grade for student, course, and semester
 * 
 * @param list - Pointer to GradeList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return Pointer to Grade if found, NULL otherwise
 */
Grade *find_grade(GradeList *list, int student_id, int course_id,
                  const char *semester);

/*
 * Finds grade by enrollment ID
 * 
 * @param list - Pointer to GradeList
 * @param enrollment_id - ID of enrollment
 * @return Pointer to Grade if found, NULL otherwise
 */
Grade *find_grade_by_enrollment(GradeList *list, int enrollment_id);

/* ============================================
 * Display Functions
 * ============================================ */

/*
 * Displays detailed information about a grade
 * 
 * @param grade - Pointer to Grade to display
 */
void display_grade(const Grade *grade);

/*
 * Displays all grades in table format
 * 
 * @param list - Pointer to GradeList
 */
void display_all_grades(const GradeList *list);

/*
 * Displays a student's transcript
 * 
 * @param grades - Pointer to GradeList
 * @param students - Pointer to StudentList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 */
void display_transcript(GradeList *grades, StudentList *students,
                        CourseList *courses, int student_id);

/*
 * Displays course statistics
 * 
 * @param stats - Pointer to CourseStats to display
 */
void display_course_stats(const CourseStats *stats);

/*
 * Displays grade distribution as a bar chart
 * 
 * @param distribution - Array of grade counts
 */
void display_grade_distribution(const int *distribution);

/* ============================================
 * File I/O Functions
 * ============================================ */

/*
 * Loads grades from a CSV file
 * 
 * @param list - Pointer to GradeList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int load_grades(GradeList *list, const char *filename);

/*
 * Saves grades to a CSV file
 * 
 * @param list - Pointer to GradeList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int save_grades(const GradeList *list, const char *filename);

/* ============================================
 * Validation Functions
 * ============================================ */

/*
 * Validates all fields of a grade structure
 * 
 * @param grade - Pointer to Grade to validate
 * @return SUCCESS or specific error code
 */
int validate_grade_record(const Grade *grade);

/*
 * Checks if a grade already exists for a student/course/semester
 * 
 * @param list - Pointer to GradeList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return 1 if exists, 0 otherwise
 */
int grade_exists(GradeList *list, int student_id, int course_id,
                 const char *semester);

/* ============================================
 * Utility Functions
 * ============================================ */

/*
 * Creates a copy of a grade
 * 
 * @param dest - Destination grade pointer
 * @param src - Source grade pointer
 */
void copy_grade(Grade *dest, const Grade *src);

/*
 * Generates a new unique grade ID
 * 
 * @param list - Pointer to GradeList
 * @return Generated ID or -1 on error
 */
int generate_grade_id(GradeList *list);

/*
 * Gets the count of grades in the list
 * 
 * @param list - Pointer to GradeList
 * @return Number of grades
 */
int get_grade_count(const GradeList *list);

/*
 * Gets total credits earned by a student
 * 
 * @param grades - Pointer to GradeList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 * @return Total credits earned
 */
int get_total_credits(GradeList *grades, CourseList *courses, int student_id);

#endif /* GRADE_H */
