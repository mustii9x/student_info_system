/*
 * menu.h
 * Menu System Header for Student Information System
 * 
 * This module provides the main menu interface and all sub-menus
 * for navigating and using the system.
 * 
 */

#ifndef MENU_H
#define MENU_H

#include "utils.h"
#include "student.h"
#include "course.h"
#include "professor.h"
#include "enrollment.h"
#include "grade.h"

/* Data file paths */
#define STUDENTS_FILE "data/students.csv"
#define COURSES_FILE "data/courses.csv"
#define PROFESSORS_FILE "data/professors.csv"
#define ENROLLMENTS_FILE "data/enrollments.csv"
#define GRADES_FILE "data/grades.csv"

/* Backup file suffix */
#define BACKUP_SUFFIX ".bak"

/* System data structure - holds all data lists */
typedef struct {
    StudentList students;
    CourseList courses;
    ProfessorList professors;
    EnrollmentList enrollments;
    GradeList grades;
    int data_modified;              /* Flag to track if data needs saving */
    char data_directory[MAX_PATH_LENGTH];  /* Path to data directory */
} SystemData;

/* ============================================
 * System Data Management Functions
 * ============================================ */

/*
 * Initializes the system data structure
 * 
 * @param data - Pointer to SystemData to initialize
 * @return SUCCESS or ERROR_MEMORY_ALLOCATION
 */
int system_init(SystemData *data);

/*
 * Frees all memory used by the system
 * 
 * @param data - Pointer to SystemData to free
 */
void system_free(SystemData *data);

/*
 * Loads all data from CSV files
 * 
 * @param data - Pointer to SystemData
 * @return SUCCESS or error code
 */
int system_load_data(SystemData *data);

/*
 * Saves all data to CSV files
 * 
 * @param data - Pointer to SystemData
 * @return SUCCESS or error code
 */
int system_save_data(SystemData *data);

/*
 * Creates backup of all data files
 * 
 * @param data - Pointer to SystemData
 * @return SUCCESS or error code
 */
int system_backup_data(SystemData *data);

/* ============================================
 * Main Menu Functions
 * ============================================ */

/*
 * Displays the main menu and handles user input
 * Main entry point for the application
 * 
 * @param data - Pointer to SystemData
 */
void main_menu(SystemData *data);

/*
 * Displays the main menu header and options
 */
void display_main_menu(void);

/* ============================================
 * Student Management Menu Functions
 * ============================================ */

/*
 * Displays and handles the student management sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void student_menu(SystemData *data);

/*
 * Handles adding a new student
 * 
 * @param data - Pointer to SystemData
 */
void handle_add_student(SystemData *data);

/*
 * Handles editing a student
 * 
 * @param data - Pointer to SystemData
 */
void handle_edit_student(SystemData *data);

/*
 * Handles deleting a student
 * 
 * @param data - Pointer to SystemData
 */
void handle_delete_student(SystemData *data);

/*
 * Handles searching for students
 * 
 * @param data - Pointer to SystemData
 */
void handle_search_student(SystemData *data);

/*
 * Handles displaying student details and transcript
 * 
 * @param data - Pointer to SystemData
 */
void handle_display_student(SystemData *data);

/* ============================================
 * Course Management Menu Functions
 * ============================================ */

/*
 * Displays and handles the course management sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void course_menu(SystemData *data);

/*
 * Handles adding a new course
 * 
 * @param data - Pointer to SystemData
 */
void handle_add_course(SystemData *data);

/*
 * Handles editing a course
 * 
 * @param data - Pointer to SystemData
 */
void handle_edit_course(SystemData *data);

/*
 * Handles deleting a course
 * 
 * @param data - Pointer to SystemData
 */
void handle_delete_course(SystemData *data);

/*
 * Handles searching for courses
 * 
 * @param data - Pointer to SystemData
 */
void handle_search_course(SystemData *data);

/*
 * Handles displaying course details
 * 
 * @param data - Pointer to SystemData
 */
void handle_display_course(SystemData *data);

/*
 * Handles managing course prerequisites
 * 
 * @param data - Pointer to SystemData
 */
void handle_course_prerequisites(SystemData *data);

/* ============================================
 * Professor Management Menu Functions
 * ============================================ */

/*
 * Displays and handles the professor management sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void professor_menu(SystemData *data);

/*
 * Handles adding a new professor
 * 
 * @param data - Pointer to SystemData
 */
void handle_add_professor(SystemData *data);

/*
 * Handles editing a professor
 * 
 * @param data - Pointer to SystemData
 */
void handle_edit_professor(SystemData *data);

/*
 * Handles deleting a professor
 * 
 * @param data - Pointer to SystemData
 */
void handle_delete_professor(SystemData *data);

/*
 * Handles searching for professors
 * 
 * @param data - Pointer to SystemData
 */
void handle_search_professor(SystemData *data);

/*
 * Handles displaying professor details
 * 
 * @param data - Pointer to SystemData
 */
void handle_display_professor(SystemData *data);

/* ============================================
 * Enrollment Management Menu Functions
 * ============================================ */

/*
 * Displays and handles the enrollment management sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void enrollment_menu(SystemData *data);

/*
 * Handles enrolling a student in a course
 * 
 * @param data - Pointer to SystemData
 */
void handle_enroll_student(SystemData *data);

/*
 * Handles dropping a student from a course
 * 
 * @param data - Pointer to SystemData
 */
void handle_drop_student(SystemData *data);

/*
 * Handles displaying student enrollments
 * 
 * @param data - Pointer to SystemData
 */
void handle_display_enrollments(SystemData *data);

/*
 * Handles displaying course roster
 * 
 * @param data - Pointer to SystemData
 */
void handle_display_roster(SystemData *data);

/* ============================================
 * Grade Management Menu Functions
 * ============================================ */

/*
 * Displays and handles the grade management sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void grade_menu(SystemData *data);

/*
 * Handles recording a new grade
 * 
 * @param data - Pointer to SystemData
 */
void handle_record_grade(SystemData *data);

/*
 * Handles updating an existing grade
 * 
 * @param data - Pointer to SystemData
 */
void handle_update_grade(SystemData *data);

/*
 * Handles displaying course statistics
 * 
 * @param data - Pointer to SystemData
 */
void handle_course_statistics(SystemData *data);

/*
 * Handles displaying grade distribution
 * 
 * @param data - Pointer to SystemData
 */
void handle_grade_distribution(SystemData *data);

/* ============================================
 * Reports Menu Functions
 * ============================================ */

/*
 * Displays and handles the reports sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void reports_menu(SystemData *data);

/*
 * Generates and displays a student transcript
 * 
 * @param data - Pointer to SystemData
 */
void handle_student_transcript(SystemData *data);

/*
 * Generates and displays a course roster report
 * 
 * @param data - Pointer to SystemData
 */
void handle_course_roster_report(SystemData *data);

/*
 * Generates and displays professor course load report
 * 
 * @param data - Pointer to SystemData
 */
void handle_professor_load_report(SystemData *data);

/*
 * Generates and displays grade statistics report
 * 
 * @param data - Pointer to SystemData
 */
void handle_grade_statistics_report(SystemData *data);

/* ============================================
 * System Options Menu Functions
 * ============================================ */

/*
 * Displays and handles the system options sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void system_menu(SystemData *data);

/*
 * Handles saving all data
 * 
 * @param data - Pointer to SystemData
 */
void handle_save_data(SystemData *data);

/*
 * Handles loading all data
 * 
 * @param data - Pointer to SystemData
 */
void handle_load_data(SystemData *data);

/*
 * Handles creating data backup
 * 
 * @param data - Pointer to SystemData
 */
void handle_backup_data(SystemData *data);

/*
 * Displays system statistics
 * 
 * @param data - Pointer to SystemData
 */
void handle_system_statistics(SystemData *data);

/* ============================================
 * Curriculum Management Menu Functions (Bonus)
 * ============================================ */

/*
 * Displays and handles the curriculum management sub-menu
 * 
 * @param data - Pointer to SystemData
 */
void curriculum_menu(SystemData *data);

/*
 * Displays degree requirements for a major
 * 
 * @param data - Pointer to SystemData
 */
void handle_view_requirements(SystemData *data);

/*
 * Shows student's progress toward degree
 * 
 * @param data - Pointer to SystemData
 */
void handle_check_progress(SystemData *data);

/*
 * Shows remaining requirements for a student
 * 
 * @param data - Pointer to SystemData
 */
void handle_remaining_requirements(SystemData *data);

/*
 * Validates if a student can graduate
 * 
 * @param data - Pointer to SystemData
 */
void handle_graduation_check(SystemData *data);

/* ============================================
 * Utility Menu Functions
 * ============================================ */

/*
 * Prompts user to confirm an action
 * 
 * @param message - Confirmation message to display
 * @return 1 if confirmed, 0 otherwise
 */
int confirm_action(const char *message);

/*
 * Displays a sub-menu header
 * 
 * @param title - Title of the sub-menu
 */
void display_submenu_header(const char *title);

/*
 * Handles exit with unsaved changes check
 * 
 * @param data - Pointer to SystemData
 * @return 1 if should exit, 0 otherwise
 */
int handle_exit(SystemData *data);

#endif /* MENU_H */
