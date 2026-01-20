/*
 * utils.h
 * Utility Functions Header for Student Information System
 * 
 * This module provides common utility functions including:
 * - Input validation (email, phone, ID, etc.)
 * - String manipulation
 * - File I/O helpers
 * - Error handling
 * - Date validation
 * 
 * Author: Student Information System Team
 * Date: Mustafa AYDIN
 */

#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* Maximum sizes for various fields */
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_LINE_LENGTH 512
#define MAX_FIELD_LENGTH 256
#define MAX_SEMESTER_LENGTH 20
#define MAX_DEPARTMENT_LENGTH 100
#define MAX_TITLE_LENGTH 50
#define MAX_OFFICE_LENGTH 20
#define MAX_COURSE_CODE_LENGTH 20
#define MAX_COURSE_NAME_LENGTH 100
#define MAX_PREREQUISITES_LENGTH 200
#define MAX_PATH_LENGTH 256
#define MAX_DATE_LENGTH 15

/* Error codes */
#define SUCCESS 0
#define ERROR_INVALID_INPUT -1
#define ERROR_FILE_NOT_FOUND -2
#define ERROR_MEMORY_ALLOCATION -3
#define ERROR_DUPLICATE_ENTRY -4
#define ERROR_NOT_FOUND -5
#define ERROR_CAPACITY_FULL -6
#define ERROR_PREREQUISITE_NOT_MET -7
#define ERROR_INVALID_FORMAT -8
#define ERROR_FILE_WRITE -9
#define ERROR_ALREADY_ENROLLED -10
#define ERROR_NOT_ENROLLED -11
#define ERROR_HAS_DEPENDENCIES -12

/* Boolean type for older C standards */
#ifndef __bool_true_false_are_defined
    #define true 1
    #define false 0
    typedef int bool;
#endif

/* ============================================
 * Input Validation Functions
 * ============================================ */

/*
 * Validates a student ID format
 * Valid format: 7-digit number starting with year (e.g., 2024001)
 * 
 * @param id - The student ID to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_student_id(int id);

/*
 * Validates an email address format
 * Must contain @ symbol and valid domain
 * 
 * @param email - The email string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_email(const char *email);

/*
 * Validates a phone number format
 * Valid format: XXX-XXXX
 * 
 * @param phone - The phone string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_phone(const char *phone);

/*
 * Validates a GPA value
 * Must be between 0.0 and 4.0
 * 
 * @param gpa - The GPA value to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_gpa(double gpa);

/*
 * Validates a year value
 * Must be between 1900 and current year + 1
 * 
 * @param year - The year to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_year(int year);

/*
 * Validates a date string
 * Valid format: YYYY-MM-DD
 * 
 * @param date - The date string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_date(const char *date);

/*
 * Validates a semester string
 * Valid format: YYYY-FALL or YYYY-SPRING
 * 
 * @param semester - The semester string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_semester(const char *semester);

/*
 * Validates a numeric grade
 * Must be between 0.0 and 100.0
 * 
 * @param grade - The numeric grade to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_numeric_grade(double grade);

/*
 * Validates a letter grade
 * Valid grades: A, A-, B+, B, B-, C+, C, C-, D+, D, F
 * 
 * @param grade - The letter grade string to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_letter_grade(const char *grade);

/*
 * Validates credits value
 * Must be between 1 and 6
 * 
 * @param credits - The credits value to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_credits(int credits);

/*
 * Validates course capacity
 * Must be between 1 and 500
 * 
 * @param capacity - The capacity value to validate
 * @return 1 if valid, 0 if invalid
 */
int validate_capacity(int capacity);

/* ============================================
 * String Manipulation Functions
 * ============================================ */

/*
 * Trims leading and trailing whitespace from a string
 * Modifies the string in place
 * 
 * @param str - The string to trim
 * @return Pointer to the trimmed string
 */
char *trim_whitespace(char *str);

/*
 * Converts a string to lowercase
 * Modifies the string in place
 * 
 * @param str - The string to convert
 */
void to_lowercase(char *str);

/*
 * Converts a string to uppercase
 * Modifies the string in place
 * 
 * @param str - The string to convert
 */
void to_uppercase(char *str);

/*
 * Safely copies a string with length limit
 * Ensures null termination
 * 
 * @param dest - Destination buffer
 * @param src - Source string
 * @param size - Maximum size of destination buffer
 */
void safe_strcpy(char *dest, const char *src, size_t size);

/*
 * Checks if a string contains only digits
 * 
 * @param str - The string to check
 * @return 1 if numeric, 0 otherwise
 */
int is_numeric(const char *str);

/*
 * Checks if a string contains only alphabetic characters and spaces
 * 
 * @param str - The string to check
 * @return 1 if alphabetic, 0 otherwise
 */
int is_alphabetic(const char *str);

/* ============================================
 * File I/O Helper Functions
 * ============================================ */

/*
 * Checks if a file exists
 * 
 * @param filename - Path to the file
 * @return 1 if exists, 0 otherwise
 */
int file_exists(const char *filename);

/*
 * Creates a backup of a file
 * Backup filename: original.bak
 * 
 * @param filename - Path to the file to backup
 * @return SUCCESS or error code
 */
int create_backup(const char *filename);

/*
 * Counts the number of lines in a file
 * 
 * @param filename - Path to the file
 * @return Number of lines or -1 on error
 */
int count_file_lines(const char *filename);

/*
 * Parses a CSV line into fields
 * Handles quoted fields with commas
 * 
 * @param line - The CSV line to parse
 * @param fields - Array of string pointers to store fields
 * @param max_fields - Maximum number of fields to parse
 * @return Number of fields parsed
 */
int parse_csv_line(char *line, char **fields, int max_fields);

/*
 * Escapes a string for CSV output
 * Adds quotes if string contains commas
 * 
 * @param str - The string to escape
 * @param buffer - Buffer to store escaped string
 * @param buffer_size - Size of the buffer
 */
void escape_csv_field(const char *str, char *buffer, size_t buffer_size);

/* ============================================
 * Input Functions
 * ============================================ */

/*
 * Gets an integer input from user with validation
 * 
 * @param prompt - The prompt to display
 * @param min - Minimum valid value
 * @param max - Maximum valid value
 * @return The validated integer or -1 on error
 */
int get_int_input(const char *prompt, int min, int max);

/*
 * Gets a string input from user
 * 
 * @param prompt - The prompt to display
 * @param buffer - Buffer to store input
 * @param size - Size of the buffer
 * @return 1 on success, 0 on error
 */
int get_string_input(const char *prompt, char *buffer, size_t size);

/*
 * Gets a double input from user with validation
 * 
 * @param prompt - The prompt to display
 * @param min - Minimum valid value
 * @param max - Maximum valid value
 * @return The validated double or -1.0 on error
 */
double get_double_input(const char *prompt, double min, double max);

/*
 * Clears the input buffer
 */
void clear_input_buffer(void);

/*
 * Waits for user to press Enter
 */
void press_enter_to_continue(void);

/* ============================================
 * Error Handling Functions
 * ============================================ */

/*
 * Gets error message for an error code
 * 
 * @param error_code - The error code
 * @return String describing the error
 */
const char *get_error_message(int error_code);

/*
 * Prints an error message to stderr
 * 
 * @param error_code - The error code
 * @param context - Additional context for the error
 */
void print_error(int error_code, const char *context);

/* ============================================
 * Grade Conversion Functions
 * ============================================ */

/*
 * Converts letter grade to GPA points
 * A=4.0, A-=3.7, B+=3.3, B=3.0, B-=2.7, etc.
 * 
 * @param letter_grade - The letter grade string
 * @return GPA points or -1.0 if invalid
 */
double letter_to_gpa(const char *letter_grade);

/*
 * Converts numeric grade to letter grade
 * 
 * @param numeric_grade - The numeric grade (0-100)
 * @param letter_grade - Buffer to store letter grade
 */
void numeric_to_letter(double numeric_grade, char *letter_grade);

/* ============================================
 * Date/Time Functions
 * ============================================ */

/*
 * Gets the current date as a string
 * 
 * @param buffer - Buffer to store the date (YYYY-MM-DD format)
 * @param size - Size of the buffer
 */
void get_current_date(char *buffer, size_t size);

/*
 * Gets the current semester based on date
 * 
 * @param buffer - Buffer to store the semester
 * @param size - Size of the buffer
 */
void get_current_semester(char *buffer, size_t size);

/* ============================================
 * Display Functions
 * ============================================ */

/*
 * Clears the screen (portable)
 */
void clear_screen(void);

/*
 * Prints a horizontal line
 * 
 * @param length - Length of the line
 * @param character - Character to use for the line
 */
void print_line(int length, char character);

/*
 * Prints a centered title
 * 
 * @param title - The title to print
 * @param width - Total width for centering
 */
void print_centered(const char *title, int width);

#endif /* UTILS_H */
