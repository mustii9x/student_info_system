/*
 * enrollment.h
 * Enrollment Management Header for Student Information System
 * 
 * This module provides functions for managing course enrollments including:
 * - Enrolling and dropping students from courses
 * - Checking prerequisites
 * - Managing course capacity
 * - Displaying enrollment information
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include "utils.h"
#include "student.h"
#include "course.h"
#include "professor.h"

/* Maximum number of enrollments the system can handle */
#define MAX_ENROLLMENTS 5000

/* Enrollment status values */
#define STATUS_ENROLLED "Enrolled"
#define STATUS_COMPLETED "Completed"
#define STATUS_DROPPED "Dropped"
#define STATUS_WITHDRAWN "Withdrawn"

/* Enrollment structure definition */
typedef struct {
    int enrollment_id;                      /* Unique identifier */
    int student_id;                         /* Reference to student */
    int course_id;                          /* Reference to course */
    int professor_id;                       /* Reference to professor */
    char semester[MAX_SEMESTER_LENGTH];     /* Semester code (e.g., 2024-FALL) */
    char enrollment_date[MAX_DATE_LENGTH];  /* Date of enrollment */
    char status[20];                        /* Enrolled, Completed, Dropped */
} Enrollment;

/* Enrollment list structure for managing all enrollments */
typedef struct {
    Enrollment *enrollments;                /* Dynamic array of enrollments */
    int count;                              /* Current number of enrollments */
    int capacity;                           /* Allocated capacity */
} EnrollmentList;

/* ============================================
 * Enrollment List Management Functions
 * ============================================ */

/*
 * Initializes the enrollment list
 * Allocates initial memory for enrollments array
 * 
 * @param list - Pointer to EnrollmentList to initialize
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int enrollment_list_init(EnrollmentList *list);

/*
 * Frees all memory used by the enrollment list
 * 
 * @param list - Pointer to EnrollmentList to free
 */
void enrollment_list_free(EnrollmentList *list);

/*
 * Expands the enrollment list capacity if needed
 * 
 * @param list - Pointer to EnrollmentList
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int enrollment_list_expand(EnrollmentList *list);

/* ============================================
 * Core Enrollment Operations
 * ============================================ */

/*
 * Enrolls a student in a course
 * Checks prerequisites and capacity
 * 
 * @param enrollments - Pointer to EnrollmentList
 * @param students - Pointer to StudentList (for validation)
 * @param courses - Pointer to CourseList (for validation and prereqs)
 * @param professors - Pointer to ProfessorList (for validation)
 * @param student_id - ID of student to enroll
 * @param course_id - ID of course
 * @param professor_id - ID of professor
 * @param semester - Semester code
 * @return SUCCESS or error code
 */
int enroll_student(EnrollmentList *enrollments, StudentList *students,
                   CourseList *courses, ProfessorList *professors,
                   int student_id, int course_id, int professor_id,
                   const char *semester);

/*
 * Drops a student from a course
 * 
 * @param list - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return SUCCESS or ERROR_NOT_ENROLLED
 */
int drop_student(EnrollmentList *list, int student_id, int course_id,
                 const char *semester);

/*
 * Updates enrollment status
 * 
 * @param list - Pointer to EnrollmentList
 * @param enrollment_id - ID of enrollment
 * @param new_status - New status string
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int update_enrollment_status(EnrollmentList *list, int enrollment_id,
                             const char *new_status);

/*
 * Deletes an enrollment record
 * 
 * @param list - Pointer to EnrollmentList
 * @param enrollment_id - ID of enrollment to delete
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int delete_enrollment(EnrollmentList *list, int enrollment_id);

/* ============================================
 * Prerequisite Checking Functions
 * ============================================ */

/*
 * Checks if a student has completed all prerequisites for a course
 * 
 * @param enrollments - Pointer to EnrollmentList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 * @param course_id - ID of course to check
 * @return 1 if all prerequisites met, 0 otherwise
 */
int check_prerequisites(EnrollmentList *enrollments, CourseList *courses,
                        int student_id, int course_id);

/*
 * Gets list of missing prerequisites for a student and course
 * 
 * @param enrollments - Pointer to EnrollmentList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param missing - Array to store missing prerequisite codes
 * @param max_missing - Maximum number of missing prerequisites to return
 * @return Number of missing prerequisites
 */
int get_missing_prerequisites(EnrollmentList *enrollments, CourseList *courses,
                              int student_id, int course_id,
                              char missing[][MAX_COURSE_CODE_LENGTH], int max_missing);

/* ============================================
 * Capacity Management Functions
 * ============================================ */

/*
 * Gets the current enrollment count for a course in a semester
 * 
 * @param list - Pointer to EnrollmentList
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return Current enrollment count
 */
int get_course_enrollment_count(EnrollmentList *list, int course_id,
                                const char *semester);

/*
 * Checks if a course has available capacity
 * 
 * @param enrollments - Pointer to EnrollmentList
 * @param courses - Pointer to CourseList
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return 1 if capacity available, 0 if full
 */
int has_capacity(EnrollmentList *enrollments, CourseList *courses,
                 int course_id, const char *semester);

/* ============================================
 * Search Functions
 * ============================================ */

/*
 * Finds an enrollment by ID
 * 
 * @param list - Pointer to EnrollmentList
 * @param enrollment_id - ID to search for
 * @return Pointer to Enrollment if found, NULL otherwise
 */
Enrollment *find_enrollment_by_id(EnrollmentList *list, int enrollment_id);

/*
 * Finds enrollments for a student
 * 
 * @param list - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param results - Array to store matching enrollments
 * @param max_results - Maximum number of results to return
 * @return Number of enrollments found
 */
int find_enrollments_by_student(EnrollmentList *list, int student_id,
                                Enrollment **results, int max_results);

/*
 * Finds enrollments for a course
 * 
 * @param list - Pointer to EnrollmentList
 * @param course_id - ID of course
 * @param results - Array to store matching enrollments
 * @param max_results - Maximum number of results to return
 * @return Number of enrollments found
 */
int find_enrollments_by_course(EnrollmentList *list, int course_id,
                               Enrollment **results, int max_results);

/*
 * Finds enrollments for a course in a specific semester
 * 
 * @param list - Pointer to EnrollmentList
 * @param course_id - ID of course
 * @param semester - Semester code
 * @param results - Array to store matching enrollments
 * @param max_results - Maximum number of results to return
 * @return Number of enrollments found
 */
int find_enrollments_by_course_semester(EnrollmentList *list, int course_id,
                                        const char *semester, Enrollment **results,
                                        int max_results);

/*
 * Finds enrollments by professor
 * 
 * @param list - Pointer to EnrollmentList
 * @param professor_id - ID of professor
 * @param results - Array to store matching enrollments
 * @param max_results - Maximum number of results to return
 * @return Number of enrollments found
 */
int find_enrollments_by_professor(EnrollmentList *list, int professor_id,
                                  Enrollment **results, int max_results);

/*
 * Finds enrollments by semester
 * 
 * @param list - Pointer to EnrollmentList
 * @param semester - Semester code
 * @param results - Array to store matching enrollments
 * @param max_results - Maximum number of results to return
 * @return Number of enrollments found
 */
int find_enrollments_by_semester(EnrollmentList *list, const char *semester,
                                 Enrollment **results, int max_results);

/*
 * Checks if a student is enrolled in a specific course in a semester
 * 
 * @param list - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return Pointer to Enrollment if found, NULL otherwise
 */
Enrollment *find_enrollment(EnrollmentList *list, int student_id,
                            int course_id, const char *semester);

/*
 * Checks if student has completed a course
 * 
 * @param list - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @return 1 if completed, 0 otherwise
 */
int has_completed_course(EnrollmentList *list, int student_id, int course_id);

/* ============================================
 * Display Functions
 * ============================================ */

/*
 * Displays detailed information about an enrollment
 * 
 * @param enrollment - Pointer to Enrollment to display
 */
void display_enrollment(const Enrollment *enrollment);

/*
 * Displays all enrollments in table format
 * 
 * @param list - Pointer to EnrollmentList
 */
void display_all_enrollments(const EnrollmentList *list);

/*
 * Displays a student's current enrollments
 * 
 * @param enrollments - Pointer to EnrollmentList
 * @param students - Pointer to StudentList
 * @param courses - Pointer to CourseList
 * @param student_id - ID of student
 */
void display_student_enrollments(EnrollmentList *enrollments, StudentList *students,
                                 CourseList *courses, int student_id);

/*
 * Displays course roster (students in a course)
 * 
 * @param enrollments - Pointer to EnrollmentList
 * @param students - Pointer to StudentList
 * @param courses - Pointer to CourseList
 * @param course_id - ID of course
 * @param semester - Semester code
 */
void display_course_roster(EnrollmentList *enrollments, StudentList *students,
                           CourseList *courses, int course_id, const char *semester);

/* ============================================
 * File I/O Functions
 * ============================================ */

/*
 * Loads enrollments from a CSV file
 * 
 * @param list - Pointer to EnrollmentList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int load_enrollments(EnrollmentList *list, const char *filename);

/*
 * Saves enrollments to a CSV file
 * 
 * @param list - Pointer to EnrollmentList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int save_enrollments(const EnrollmentList *list, const char *filename);

/* ============================================
 * Validation Functions
 * ============================================ */

/*
 * Validates all fields of an enrollment structure
 * 
 * @param enrollment - Pointer to Enrollment to validate
 * @return SUCCESS or specific error code
 */
int validate_enrollment(const Enrollment *enrollment);

/*
 * Checks if an enrollment already exists (same student, course, semester)
 * 
 * @param list - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param course_id - ID of course
 * @param semester - Semester code
 * @return 1 if exists, 0 otherwise
 */
int enrollment_exists(EnrollmentList *list, int student_id, int course_id,
                      const char *semester);

/* ============================================
 * Utility Functions
 * ============================================ */

/*
 * Creates a copy of an enrollment
 * 
 * @param dest - Destination enrollment pointer
 * @param src - Source enrollment pointer
 */
void copy_enrollment(Enrollment *dest, const Enrollment *src);

/*
 * Generates a new unique enrollment ID
 * 
 * @param list - Pointer to EnrollmentList
 * @return Generated ID or -1 on error
 */
int generate_enrollment_id(EnrollmentList *list);

/*
 * Gets the count of enrollments in the list
 * 
 * @param list - Pointer to EnrollmentList
 * @return Number of enrollments
 */
int get_enrollment_count(const EnrollmentList *list);

/*
 * Gets completed course IDs for a student
 * 
 * @param list - Pointer to EnrollmentList
 * @param student_id - ID of student
 * @param course_ids - Array to store course IDs
 * @param max_courses - Maximum number to return
 * @return Number of completed courses
 */
int get_completed_courses(EnrollmentList *list, int student_id,
                          int *course_ids, int max_courses);

#endif /* ENROLLMENT_H */
