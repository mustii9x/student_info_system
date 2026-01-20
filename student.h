/*
 * student.h
 * Student Management Header for Student Information System
 * 
 * This module provides functions for managing student records including:
 * - Adding, editing, and deleting students
 * - Searching for students
 * - Displaying student information and transcripts
 * - GPA calculation
 * 
 */

#ifndef STUDENT_H
#define STUDENT_H

#include "utils.h"

/* Maximum number of students the system can handle */
#define MAX_STUDENTS 1000

/* Student structure definition */
typedef struct {
    int student_id;                         /* Unique identifier (e.g., 2024001) */
    char first_name[MAX_NAME_LENGTH];       /* Student's first name */
    char last_name[MAX_NAME_LENGTH];        /* Student's last name */
    char email[MAX_EMAIL_LENGTH];           /* Email address */
    char phone[MAX_PHONE_LENGTH];           /* Phone number (XXX-XXXX) */
    int enrollment_year;                    /* Year enrolled */
    char major[MAX_DEPARTMENT_LENGTH];      /* Major/department */
    double gpa;                             /* Current GPA (0.0-4.0) */
} Student;

/* Student list structure for managing all students */
typedef struct {
    Student *students;                      /* Dynamic array of students */
    int count;                              /* Current number of students */
    int capacity;                           /* Allocated capacity */
} StudentList;

/* ============================================
 * Student List Management Functions
 * ============================================ */

/*
 * Initializes the student list
 * Allocates initial memory for students array
 * 
 * @param list - Pointer to StudentList to initialize
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int student_list_init(StudentList *list);

/*
 * Frees all memory used by the student list
 * 
 * @param list - Pointer to StudentList to free
 */
void student_list_free(StudentList *list);

/*
 * Expands the student list capacity if needed
 * 
 * @param list - Pointer to StudentList
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int student_list_expand(StudentList *list);

/* ============================================
 * CRUD Operations
 * ============================================ */

/*
 * Adds a new student to the list
 * 
 * @param list - Pointer to StudentList
 * @param student - Pointer to Student to add
 * @return SUCCESS, ERROR_DUPLICATE_ENTRY, or ERROR_MEMORY_ALLOCATION
 */
int add_student(StudentList *list, const Student *student);

/*
 * Edits an existing student's information
 * 
 * @param list - Pointer to StudentList
 * @param student_id - ID of student to edit
 * @param updated - Pointer to Student with updated information
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int edit_student(StudentList *list, int student_id, const Student *updated);

/*
 * Deletes a student from the list
 * 
 * @param list - Pointer to StudentList
 * @param student_id - ID of student to delete
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int delete_student(StudentList *list, int student_id);

/* ============================================
 * Search Functions
 * ============================================ */

/*
 * Finds a student by ID
 * 
 * @param list - Pointer to StudentList
 * @param student_id - ID to search for
 * @return Pointer to Student if found, NULL otherwise
 */
Student *find_student_by_id(StudentList *list, int student_id);

/*
 * Finds students by name (partial match)
 * 
 * @param list - Pointer to StudentList
 * @param name - Name to search for (first or last)
 * @param results - Array to store matching students
 * @param max_results - Maximum number of results to return
 * @return Number of students found
 */
int find_students_by_name(StudentList *list, const char *name, 
                          Student **results, int max_results);

/*
 * Finds a student by email
 * 
 * @param list - Pointer to StudentList
 * @param email - Email to search for
 * @return Pointer to Student if found, NULL otherwise
 */
Student *find_student_by_email(StudentList *list, const char *email);

/*
 * Finds students by major
 * 
 * @param list - Pointer to StudentList
 * @param major - Major to search for
 * @param results - Array to store matching students
 * @param max_results - Maximum number of results to return
 * @return Number of students found
 */
int find_students_by_major(StudentList *list, const char *major,
                           Student **results, int max_results);

/*
 * Finds students by enrollment year
 * 
 * @param list - Pointer to StudentList
 * @param year - Year to search for
 * @param results - Array to store matching students
 * @param max_results - Maximum number of results to return
 * @return Number of students found
 */
int find_students_by_year(StudentList *list, int year,
                          Student **results, int max_results);

/* ============================================
 * Display Functions
 * ============================================ */

/*
 * Displays detailed information about a student
 * 
 * @param student - Pointer to Student to display
 */
void display_student(const Student *student);

/*
 * Displays a list of students in table format
 * 
 * @param list - Pointer to StudentList
 */
void display_all_students(const StudentList *list);

/*
 * Displays student information in a compact single line
 * 
 * @param student - Pointer to Student to display
 */
void display_student_brief(const Student *student);

/* ============================================
 * File I/O Functions
 * ============================================ */

/*
 * Loads students from a CSV file
 * 
 * @param list - Pointer to StudentList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int load_students(StudentList *list, const char *filename);

/*
 * Saves students to a CSV file
 * 
 * @param list - Pointer to StudentList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int save_students(const StudentList *list, const char *filename);

/* ============================================
 * Validation Functions
 * ============================================ */

/*
 * Validates all fields of a student structure
 * 
 * @param student - Pointer to Student to validate
 * @return SUCCESS or specific error code
 */
int validate_student(const Student *student);

/*
 * Checks if a student ID already exists in the list
 * 
 * @param list - Pointer to StudentList
 * @param student_id - ID to check
 * @return 1 if exists, 0 otherwise
 */
int student_exists(StudentList *list, int student_id);

/* ============================================
 * GPA Functions
 * ============================================ */

/*
 * Updates a student's GPA
 * Should be called after grade changes
 * 
 * @param list - Pointer to StudentList
 * @param student_id - ID of student
 * @param new_gpa - New GPA value
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int update_student_gpa(StudentList *list, int student_id, double new_gpa);

/* ============================================
 * Input Functions (Interactive)
 * ============================================ */

/*
 * Gets student information from user input
 * 
 * @param student - Pointer to Student to fill
 * @param is_new - 1 if new student (requires ID), 0 for edit
 * @return SUCCESS or ERROR_INVALID_INPUT
 */
int input_student_data(Student *student, int is_new);

/* ============================================
 * Utility Functions
 * ============================================ */

/*
 * Creates a copy of a student
 * 
 * @param dest - Destination student pointer
 * @param src - Source student pointer
 */
void copy_student(Student *dest, const Student *src);

/*
 * Generates a new unique student ID
 * Based on current year and next available number
 * 
 * @param list - Pointer to StudentList
 * @param year - Enrollment year
 * @return Generated ID or -1 on error
 */
int generate_student_id(StudentList *list, int year);

/*
 * Gets the count of students in the list
 * 
 * @param list - Pointer to StudentList
 * @return Number of students
 */
int get_student_count(const StudentList *list);

#endif /* STUDENT_H */
