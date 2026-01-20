/*
 * course.h
 * Course Management Header for Student Information System
 * 
 * This module provides functions for managing course records including:
 * - Adding, editing, and deleting courses
 * - Searching for courses
 * - Managing course capacity and prerequisites
 * - Displaying course information
 * 
 */

#ifndef COURSE_H
#define COURSE_H

#include "utils.h"

/* Maximum number of courses the system can handle */
#define MAX_COURSES 500

/* Maximum number of prerequisites per course */
#define MAX_PREREQUISITES 10

/* Course structure definition */
typedef struct {
    int course_id;                              /* Unique identifier */
    char course_code[MAX_COURSE_CODE_LENGTH];   /* Course code (e.g., CS101) */
    char course_name[MAX_COURSE_NAME_LENGTH];   /* Full course name */
    int credits;                                /* Credit hours (1-6) */
    int capacity;                               /* Maximum enrollment */
    char department[MAX_DEPARTMENT_LENGTH];     /* Department offering course */
    char prerequisites[MAX_PREREQUISITES_LENGTH]; /* Comma-separated prereqs */
} Course;

/* Course list structure for managing all courses */
typedef struct {
    Course *courses;                            /* Dynamic array of courses */
    int count;                                  /* Current number of courses */
    int capacity;                               /* Allocated capacity */
} CourseList;

/* ============================================
 * Course List Management Functions
 * ============================================ */

/*
 * Initializes the course list
 * Allocates initial memory for courses array
 * 
 * @param list - Pointer to CourseList to initialize
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int course_list_init(CourseList *list);

/*
 * Frees all memory used by the course list
 * 
 * @param list - Pointer to CourseList to free
 */
void course_list_free(CourseList *list);

/*
 * Expands the course list capacity if needed
 * 
 * @param list - Pointer to CourseList
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int course_list_expand(CourseList *list);

/* ============================================
 * CRUD Operations
 * ============================================ */

/*
 * Adds a new course to the list
 * 
 * @param list - Pointer to CourseList
 * @param course - Pointer to Course to add
 * @return SUCCESS, ERROR_DUPLICATE_ENTRY, or ERROR_MEMORY_ALLOCATION
 */
int add_course(CourseList *list, const Course *course);

/*
 * Edits an existing course's information
 * 
 * @param list - Pointer to CourseList
 * @param course_id - ID of course to edit
 * @param updated - Pointer to Course with updated information
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int edit_course(CourseList *list, int course_id, const Course *updated);

/*
 * Deletes a course from the list
 * 
 * @param list - Pointer to CourseList
 * @param course_id - ID of course to delete
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int delete_course(CourseList *list, int course_id);

/* ============================================
 * Search Functions
 * ============================================ */

/*
 * Finds a course by ID
 * 
 * @param list - Pointer to CourseList
 * @param course_id - ID to search for
 * @return Pointer to Course if found, NULL otherwise
 */
Course *find_course_by_id(CourseList *list, int course_id);

/*
 * Finds a course by course code
 * 
 * @param list - Pointer to CourseList
 * @param course_code - Course code to search for
 * @return Pointer to Course if found, NULL otherwise
 */
Course *find_course_by_code(CourseList *list, const char *course_code);

/*
 * Finds courses by name (partial match)
 * 
 * @param list - Pointer to CourseList
 * @param name - Name to search for
 * @param results - Array to store matching courses
 * @param max_results - Maximum number of results to return
 * @return Number of courses found
 */
int find_courses_by_name(CourseList *list, const char *name,
                         Course **results, int max_results);

/*
 * Finds courses by department
 * 
 * @param list - Pointer to CourseList
 * @param department - Department to search for
 * @param results - Array to store matching courses
 * @param max_results - Maximum number of results to return
 * @return Number of courses found
 */
int find_courses_by_department(CourseList *list, const char *department,
                               Course **results, int max_results);

/* ============================================
 * Prerequisite Functions
 * ============================================ */

/*
 * Gets the prerequisites for a course as an array of course codes
 * 
 * @param course - Pointer to Course
 * @param prereq_codes - Array to store prerequisite codes
 * @param max_prereqs - Maximum number of prerequisites to return
 * @return Number of prerequisites found
 */
int get_prerequisites(const Course *course, char prereq_codes[][MAX_COURSE_CODE_LENGTH],
                      int max_prereqs);

/*
 * Sets the prerequisites for a course
 * 
 * @param course - Pointer to Course
 * @param prereq_codes - Array of prerequisite course codes
 * @param num_prereqs - Number of prerequisites
 */
void set_prerequisites(Course *course, char prereq_codes[][MAX_COURSE_CODE_LENGTH],
                       int num_prereqs);

/*
 * Adds a prerequisite to a course
 * 
 * @param course - Pointer to Course
 * @param prereq_code - Course code of prerequisite
 * @return SUCCESS or ERROR_DUPLICATE_ENTRY
 */
int add_prerequisite(Course *course, const char *prereq_code);

/*
 * Removes a prerequisite from a course
 * 
 * @param course - Pointer to Course
 * @param prereq_code - Course code of prerequisite to remove
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int remove_prerequisite(Course *course, const char *prereq_code);

/*
 * Checks if a course code is a prerequisite
 * 
 * @param course - Pointer to Course
 * @param prereq_code - Course code to check
 * @return 1 if is prerequisite, 0 otherwise
 */
int is_prerequisite(const Course *course, const char *prereq_code);

/* ============================================
 * Display Functions
 * ============================================ */

/*
 * Displays detailed information about a course
 * 
 * @param course - Pointer to Course to display
 */
void display_course(const Course *course);

/*
 * Displays a list of courses in table format
 * 
 * @param list - Pointer to CourseList
 */
void display_all_courses(const CourseList *list);

/*
 * Displays course information in a compact single line
 * 
 * @param course - Pointer to Course to display
 */
void display_course_brief(const Course *course);

/* ============================================
 * File I/O Functions
 * ============================================ */

/*
 * Loads courses from a CSV file
 * 
 * @param list - Pointer to CourseList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int load_courses(CourseList *list, const char *filename);

/*
 * Saves courses to a CSV file
 * 
 * @param list - Pointer to CourseList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int save_courses(const CourseList *list, const char *filename);

/* ============================================
 * Validation Functions
 * ============================================ */

/*
 * Validates all fields of a course structure
 * 
 * @param course - Pointer to Course to validate
 * @return SUCCESS or specific error code
 */
int validate_course(const Course *course);

/*
 * Checks if a course ID already exists in the list
 * 
 * @param list - Pointer to CourseList
 * @param course_id - ID to check
 * @return 1 if exists, 0 otherwise
 */
int course_exists(CourseList *list, int course_id);

/*
 * Checks if a course code already exists in the list
 * 
 * @param list - Pointer to CourseList
 * @param course_code - Code to check
 * @return 1 if exists, 0 otherwise
 */
int course_code_exists(CourseList *list, const char *course_code);

/* ============================================
 * Input Functions (Interactive)
 * ============================================ */

/*
 * Gets course information from user input
 * 
 * @param course - Pointer to Course to fill
 * @param is_new - 1 if new course (requires ID), 0 for edit
 * @return SUCCESS or ERROR_INVALID_INPUT
 */
int input_course_data(Course *course, int is_new);

/* ============================================
 * Utility Functions
 * ============================================ */

/*
 * Creates a copy of a course
 * 
 * @param dest - Destination course pointer
 * @param src - Source course pointer
 */
void copy_course(Course *dest, const Course *src);

/*
 * Generates a new unique course ID
 * 
 * @param list - Pointer to CourseList
 * @return Generated ID or -1 on error
 */
int generate_course_id(CourseList *list);

/*
 * Gets the count of courses in the list
 * 
 * @param list - Pointer to CourseList
 * @return Number of courses
 */
int get_course_count(const CourseList *list);

#endif /* COURSE_H */
