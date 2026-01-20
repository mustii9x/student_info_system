/*
 * main.c
 * Main entry point for Student Information System
 * 
 * Author: Mustafa AYDIN
 * Date: December 2025
 */

#include "menu.h"

int main(void) {
    SystemData data;
    
    printf("\n");
    print_line(50, '=');
    printf("  Welcome to Student Information System\n");
    print_line(50, '=');
    printf("\n");
    
    /* Initialize system */
    if (system_init(&data) != SUCCESS) {
        fprintf(stderr, "Error: Failed to initialize system.\n");
        return 1;
    }
    
    /* Load data from files */
    printf("Loading data...\n");
    system_load_data(&data);
    
    printf("Loaded %d students\n", get_student_count(&data.students));
    printf("Loaded %d courses\n", get_course_count(&data.courses));
    printf("Loaded %d professors\n", get_professor_count(&data.professors));
    printf("Loaded %d enrollments\n", get_enrollment_count(&data.enrollments));
    printf("Loaded %d grades\n", get_grade_count(&data.grades));
    
    printf("\nSystem ready.\n");
    
    /* Run main menu */
    main_menu(&data);
    
    /* Cleanup */
    system_free(&data);
    
    return 0;
}
