/*
 * professor.h
 * Professor Management Header for Student Information System
 * 
 * This module provides functions for managing professor records including:
 * - Adding, editing, and deleting professors
 * - Searching for professors
 * - Assigning courses to professors
 * - Displaying professor information
 * 
 */

#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "utils.h"

/* Maximum number of professors the system can handle */
#define MAX_PROFESSORS 200

/* Professor structure definition */
typedef struct {
    int professor_id;                       /* Unique identifier (e.g., 5001) */
    char first_name[MAX_NAME_LENGTH];       /* Professor's first name */
    char last_name[MAX_NAME_LENGTH];        /* Professor's last name */
    char email[MAX_EMAIL_LENGTH];           /* Email address */
    char phone[MAX_PHONE_LENGTH];           /* Phone number (XXX-XXXX) */
    char department[MAX_DEPARTMENT_LENGTH]; /* Department */
    char title[MAX_TITLE_LENGTH];           /* Academic title */
    char office[MAX_OFFICE_LENGTH];         /* Office location */
} Professor;

/* Professor list structure for managing all professors */
typedef struct {
    Professor *professors;                  /* Dynamic array of professors */
    int count;                              /* Current number of professors */
    int capacity;                           /* Allocated capacity */
} ProfessorList;

/* ============================================
 * Professor List Management Functions
 * ============================================ */

/*
 * Initializes the professor list
 * Allocates initial memory for professors array
 * 
 * @param list - Pointer to ProfessorList to initialize
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int professor_list_init(ProfessorList *list);

/*
 * Frees all memory used by the professor list
 * 
 * @param list - Pointer to ProfessorList to free
 */
void professor_list_free(ProfessorList *list);

/*
 * Expands the professor list capacity if needed
 * 
 * @param list - Pointer to ProfessorList
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int professor_list_expand(ProfessorList *list);

/* ============================================
 * CRUD Operations
 * ============================================ */

/*
 * Adds a new professor to the list
 * 
 * @param list - Pointer to ProfessorList
 * @param professor - Pointer to Professor to add
 * @return SUCCESS, ERROR_DUPLICATE_ENTRY, or ERROR_MEMORY_ALLOCATION
 */
int add_professor(ProfessorList *list, const Professor *professor);

/*
 * Edits an existing professor's information
 * 
 * @param list - Pointer to ProfessorList
 * @param professor_id - ID of professor to edit
 * @param updated - Pointer to Professor with updated information
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int edit_professor(ProfessorList *list, int professor_id, const Professor *updated);

/*
 * Deletes a professor from the list
 * 
 * @param list - Pointer to ProfessorList
 * @param professor_id - ID of professor to delete
 * @return SUCCESS or ERROR_NOT_FOUND
 */
int delete_professor(ProfessorList *list, int professor_id);

/* ============================================
 * Search Functions
 * ============================================ */

/*
 * Finds a professor by ID
 * 
 * @param list - Pointer to ProfessorList
 * @param professor_id - ID to search for
 * @return Pointer to Professor if found, NULL otherwise
 */
Professor *find_professor_by_id(ProfessorList *list, int professor_id);

/*
 * Finds professors by name (partial match)
 * 
 * @param list - Pointer to ProfessorList
 * @param name - Name to search for (first or last)
 * @param results - Array to store matching professors
 * @param max_results - Maximum number of results to return
 * @return Number of professors found
 */
int find_professors_by_name(ProfessorList *list, const char *name,
                            Professor **results, int max_results);

/*
 * Finds a professor by email
 * 
 * @param list - Pointer to ProfessorList
 * @param email - Email to search for
 * @return Pointer to Professor if found, NULL otherwise
 */
Professor *find_professor_by_email(ProfessorList *list, const char *email);

/*
 * Finds professors by department
 * 
 * @param list - Pointer to ProfessorList
 * @param department - Department to search for
 * @param results - Array to store matching professors
 * @param max_results - Maximum number of results to return
 * @return Number of professors found
 */
int find_professors_by_department(ProfessorList *list, const char *department,
                                  Professor **results, int max_results);

/*
 * Finds professors by title
 * 
 * @param list - Pointer to ProfessorList
 * @param title - Title to search for
 * @param results - Array to store matching professors
 * @param max_results - Maximum number of results to return
 * @return Number of professors found
 */
int find_professors_by_title(ProfessorList *list, const char *title,
                             Professor **results, int max_results);

/* ============================================
 * Display Functions
 * ============================================ */

/*
 * Displays detailed information about a professor
 * 
 * @param professor - Pointer to Professor to display
 */
void display_professor(const Professor *professor);

/*
 * Displays a list of professors in table format
 * 
 * @param list - Pointer to ProfessorList
 */
void display_all_professors(const ProfessorList *list);

/*
 * Displays professor information in a compact single line
 * 
 * @param professor - Pointer to Professor to display
 */
void display_professor_brief(const Professor *professor);

/* ============================================
 * File I/O Functions
 * ============================================ */

/*
 * Loads professors from a CSV file
 * 
 * @param list - Pointer to ProfessorList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int load_professors(ProfessorList *list, const char *filename);

/*
 * Saves professors to a CSV file
 * 
 * @param list - Pointer to ProfessorList
 * @param filename - Path to CSV file
 * @return SUCCESS or error code
 */
int save_professors(const ProfessorList *list, const char *filename);

/* ============================================
 * Validation Functions
 * ============================================ */

/*
 * Validates all fields of a professor structure
 * 
 * @param professor - Pointer to Professor to validate
 * @return SUCCESS or specific error code
 */
int validate_professor(const Professor *professor);

/*
 * Checks if a professor ID already exists in the list
 * 
 * @param list - Pointer to ProfessorList
 * @param professor_id - ID to check
 * @return 1 if exists, 0 otherwise
 */
int professor_exists(ProfessorList *list, int professor_id);

/* ============================================
 * Input Functions (Interactive)
 * ============================================ */

/*
 * Gets professor information from user input
 * 
 * @param professor - Pointer to Professor to fill
 * @param is_new - 1 if new professor (requires ID), 0 for edit
 * @return SUCCESS or ERROR_INVALID_INPUT
 */
int input_professor_data(Professor *professor, int is_new);

/* ============================================
 * Utility Functions
 * ============================================ */

/*
 * Creates a copy of a professor
 * 
 * @param dest - Destination professor pointer
 * @param src - Source professor pointer
 */
void copy_professor(Professor *dest, const Professor *src);

/*
 * Generates a new unique professor ID
 * 
 * @param list - Pointer to ProfessorList
 * @return Generated ID or -1 on error
 */
int generate_professor_id(ProfessorList *list);

/*
 * Gets the count of professors in the list
 * 
 * @param list - Pointer to ProfessorList
 * @return Number of professors
 */
int get_professor_count(const ProfessorList *list);

#endif /* PROFESSOR_H */
