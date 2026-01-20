/*
 * menu.c
 * Menu System Implementation
 */

#include "menu.h"

/* ============================================
 * System Data Management
 * ============================================ */

int system_init(SystemData *data) {
    if (data == NULL) return ERROR_INVALID_INPUT;
    
    int result;
    
    result = student_list_init(&data->students);
    if (result != SUCCESS) return result;
    
    result = course_list_init(&data->courses);
    if (result != SUCCESS) return result;
    
    result = professor_list_init(&data->professors);
    if (result != SUCCESS) return result;
    
    result = enrollment_list_init(&data->enrollments);
    if (result != SUCCESS) return result;
    
    result = grade_list_init(&data->grades);
    if (result != SUCCESS) return result;
    
    data->data_modified = 0;
    safe_strcpy(data->data_directory, "data", MAX_PATH_LENGTH);
    
    return SUCCESS;
}

void system_free(SystemData *data) {
    if (data == NULL) return;
    
    student_list_free(&data->students);
    course_list_free(&data->courses);
    professor_list_free(&data->professors);
    enrollment_list_free(&data->enrollments);
    grade_list_free(&data->grades);
}

int system_load_data(SystemData *data) {
    if (data == NULL) return ERROR_INVALID_INPUT;
    
    char path[MAX_PATH_LENGTH];
    
    snprintf(path, sizeof(path), "%s/students.csv", data->data_directory);
    load_students(&data->students, path);
    
    snprintf(path, sizeof(path), "%s/courses.csv", data->data_directory);
    load_courses(&data->courses, path);
    
    snprintf(path, sizeof(path), "%s/professors.csv", data->data_directory);
    load_professors(&data->professors, path);
    
    snprintf(path, sizeof(path), "%s/enrollments.csv", data->data_directory);
    load_enrollments(&data->enrollments, path);
    
    snprintf(path, sizeof(path), "%s/grades.csv", data->data_directory);
    load_grades(&data->grades, path);
    
    data->data_modified = 0;
    return SUCCESS;
}

int system_save_data(SystemData *data) {
    if (data == NULL) return ERROR_INVALID_INPUT;
    
    char path[MAX_PATH_LENGTH];
    
    snprintf(path, sizeof(path), "%s/students.csv", data->data_directory);
    save_students(&data->students, path);
    
    snprintf(path, sizeof(path), "%s/courses.csv", data->data_directory);
    save_courses(&data->courses, path);
    
    snprintf(path, sizeof(path), "%s/professors.csv", data->data_directory);
    save_professors(&data->professors, path);
    
    snprintf(path, sizeof(path), "%s/enrollments.csv", data->data_directory);
    save_enrollments(&data->enrollments, path);
    
    snprintf(path, sizeof(path), "%s/grades.csv", data->data_directory);
    save_grades(&data->grades, path);
    
    data->data_modified = 0;
    printf("All data saved successfully.\n");
    return SUCCESS;
}

int system_backup_data(SystemData *data) {
    if (data == NULL) return ERROR_INVALID_INPUT;
    
    char path[MAX_PATH_LENGTH];
    
    snprintf(path, sizeof(path), "%s/students.csv", data->data_directory);
    create_backup(path);
    
    snprintf(path, sizeof(path), "%s/courses.csv", data->data_directory);
    create_backup(path);
    
    snprintf(path, sizeof(path), "%s/professors.csv", data->data_directory);
    create_backup(path);
    
    snprintf(path, sizeof(path), "%s/enrollments.csv", data->data_directory);
    create_backup(path);
    
    snprintf(path, sizeof(path), "%s/grades.csv", data->data_directory);
    create_backup(path);
    
    printf("Backup created successfully.\n");
    return SUCCESS;
}

/* ============================================
 * Utility Menu Functions
 * ============================================ */

int confirm_action(const char *message) {
    printf("%s (y/n): ", message);
    char buffer[10];
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) return 0;
    return (buffer[0] == 'y' || buffer[0] == 'Y');
}

void display_submenu_header(const char *title) {
    printf("\n");
    print_line(40, '=');
    printf("  %s\n", title);
    print_line(40, '=');
}

int handle_exit(SystemData *data) {
    if (data->data_modified) {
        if (confirm_action("You have unsaved changes. Save before exit?")) {
            system_save_data(data);
        }
    }
    return 1;
}

/* ============================================
 * Main Menu
 * ============================================ */

void display_main_menu(void) {
    printf("\n");
    print_line(40, '=');
    printf("  STUDENT INFORMATION SYSTEM\n");
    print_line(40, '=');
    printf("1. Student Management\n");
    printf("2. Course Management\n");
    printf("3. Professor Management\n");
    printf("4. Enrollment Management\n");
    printf("5. Grade Management\n");
    printf("6. Reports\n");
    printf("7. System Options\n");
    printf("8. Curriculum Management (Bonus)\n");
    printf("0. Exit\n");
    print_line(40, '-');
}

void main_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_main_menu();
        choice = get_int_input("Enter your choice: ", 0, 8);
        
        switch (choice) {
            case 1: student_menu(data); break;
            case 2: course_menu(data); break;
            case 3: professor_menu(data); break;
            case 4: enrollment_menu(data); break;
            case 5: grade_menu(data); break;
            case 6: reports_menu(data); break;
            case 7: system_menu(data); break;
            case 8: curriculum_menu(data); break;
            case 0:
                if (handle_exit(data)) {
                    printf("Goodbye!\n");
                    return;
                }
                break;
            default:
                printf("Invalid choice.\n");
        }
    }
}

/* ============================================
 * Student Management Menu
 * ============================================ */

void student_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("STUDENT MANAGEMENT");
        printf("1. Add New Student\n");
        printf("2. Edit Student\n");
        printf("3. Delete Student\n");
        printf("4. Search Student\n");
        printf("5. Display Student Details\n");
        printf("6. List All Students\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 6);
        
        switch (choice) {
            case 1: handle_add_student(data); break;
            case 2: handle_edit_student(data); break;
            case 3: handle_delete_student(data); break;
            case 4: handle_search_student(data); break;
            case 5: handle_display_student(data); break;
            case 6: display_all_students(&data->students); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_add_student(SystemData *data) {
    Student student;
    
    printf("\n--- Add New Student ---\n");
    
    if (input_student_data(&student, 1) != SUCCESS) {
        printf("Error: Invalid input.\n");
        return;
    }
    
    if (student_exists(&data->students, student.student_id)) {
        printf("Error: Student ID %d already exists.\n", student.student_id);
        return;
    }
    
    int result = add_student(&data->students, &student);
    if (result == SUCCESS) {
        printf("Student added successfully.\n");
        data->data_modified = 1;
    } else {
        print_error(result, "adding student");
    }
}

void handle_edit_student(SystemData *data) {
    printf("\n--- Edit Student ---\n");
    
    int id = get_int_input("Enter Student ID to edit: ", 2000001, 2099999);
    
    Student *s = find_student_by_id(&data->students, id);
    if (s == NULL) {
        printf("Error: Student not found.\n");
        return;
    }
    
    printf("Current info:\n");
    display_student(s);
    
    Student updated;
    copy_student(&updated, s);
    
    printf("\nEnter new information (press Enter to keep current):\n");
    
    char buffer[MAX_LINE_LENGTH];
    
    printf("First Name [%s]: ", s->first_name);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.first_name, trim_whitespace(buffer), MAX_NAME_LENGTH);
    }
    
    printf("Last Name [%s]: ", s->last_name);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.last_name, trim_whitespace(buffer), MAX_NAME_LENGTH);
    }
    
    printf("Email [%s]: ", s->email);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        if (validate_email(trim_whitespace(buffer))) {
            safe_strcpy(updated.email, trim_whitespace(buffer), MAX_EMAIL_LENGTH);
        } else {
            printf("Invalid email, keeping old value.\n");
        }
    }
    
    printf("Phone [%s]: ", s->phone);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        if (validate_phone(trim_whitespace(buffer))) {
            safe_strcpy(updated.phone, trim_whitespace(buffer), MAX_PHONE_LENGTH);
        } else {
            printf("Invalid phone, keeping old value.\n");
        }
    }
    
    printf("Major [%s]: ", s->major);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.major, trim_whitespace(buffer), MAX_DEPARTMENT_LENGTH);
    }
    
    if (edit_student(&data->students, id, &updated) == SUCCESS) {
        printf("Student updated successfully.\n");
        data->data_modified = 1;
    }
}

void handle_delete_student(SystemData *data) {
    printf("\n--- Delete Student ---\n");
    
    int id = get_int_input("Enter Student ID to delete: ", 2000001, 2099999);
    
    Student *s = find_student_by_id(&data->students, id);
    if (s == NULL) {
        printf("Error: Student not found.\n");
        return;
    }
    
    display_student(s);
    
    if (!confirm_action("Are you sure you want to delete this student?")) {
        printf("Deletion cancelled.\n");
        return;
    }
    
    if (delete_student(&data->students, id) == SUCCESS) {
        printf("Student deleted successfully.\n");
        data->data_modified = 1;
    }
}

void handle_search_student(SystemData *data) {
    printf("\n--- Search Student ---\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    printf("3. Search by Email\n");
    
    int choice = get_int_input("Enter choice: ", 1, 3);
    
    if (choice == 1) {
        int id = get_int_input("Enter Student ID: ", 2000001, 2099999);
        Student *s = find_student_by_id(&data->students, id);
        if (s != NULL) {
            display_student(s);
        } else {
            printf("Student not found.\n");
        }
    } else if (choice == 2) {
        char name[MAX_NAME_LENGTH];
        get_string_input("Enter name to search: ", name, MAX_NAME_LENGTH);
        
        Student *results[50];
        int count = find_students_by_name(&data->students, name, results, 50);
        
        if (count > 0) {
            printf("\nFound %d student(s):\n", count);
            for (int i = 0; i < count; i++) {
                display_student_brief(results[i]);
            }
        } else {
            printf("No students found.\n");
        }
    } else if (choice == 3) {
        char email[MAX_EMAIL_LENGTH];
        get_string_input("Enter email: ", email, MAX_EMAIL_LENGTH);
        
        Student *s = find_student_by_email(&data->students, email);
        if (s != NULL) {
            display_student(s);
        } else {
            printf("Student not found.\n");
        }
    }
}

void handle_display_student(SystemData *data) {
    printf("\n--- Display Student Details ---\n");
    
    int id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    
    Student *s = find_student_by_id(&data->students, id);
    if (s == NULL) {
        printf("Error: Student not found.\n");
        return;
    }
    
    display_student(s);
    
    /* Calculate and display current GPA */
    double gpa = calculate_student_gpa(&data->grades, &data->courses, id);
    printf("Calculated GPA: %.2f\n", gpa);
    
    /* Show enrollments */
    display_student_enrollments(&data->enrollments, &data->students, &data->courses, id);
}

/* ============================================
 * Course Management Menu
 * ============================================ */

void course_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("COURSE MANAGEMENT");
        printf("1. Add New Course\n");
        printf("2. Edit Course\n");
        printf("3. Delete Course\n");
        printf("4. Search Course\n");
        printf("5. Display Course Details\n");
        printf("6. List All Courses\n");
        printf("7. Manage Prerequisites\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 7);
        
        switch (choice) {
            case 1: handle_add_course(data); break;
            case 2: handle_edit_course(data); break;
            case 3: handle_delete_course(data); break;
            case 4: handle_search_course(data); break;
            case 5: handle_display_course(data); break;
            case 6: display_all_courses(&data->courses); break;
            case 7: handle_course_prerequisites(data); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_add_course(SystemData *data) {
    Course course;
    
    printf("\n--- Add New Course ---\n");
    
    if (input_course_data(&course, 1) != SUCCESS) {
        printf("Error: Invalid input.\n");
        return;
    }
    
    int result = add_course(&data->courses, &course);
    if (result == SUCCESS) {
        printf("Course added successfully.\n");
        data->data_modified = 1;
    } else {
        print_error(result, "adding course");
    }
}

void handle_edit_course(SystemData *data) {
    printf("\n--- Edit Course ---\n");
    
    int id = get_int_input("Enter Course ID to edit: ", 1, 99999);
    
    Course *c = find_course_by_id(&data->courses, id);
    if (c == NULL) {
        printf("Error: Course not found.\n");
        return;
    }
    
    display_course(c);
    
    Course updated;
    copy_course(&updated, c);
    
    char buffer[MAX_LINE_LENGTH];
    
    printf("\nEnter new information (press Enter to keep current):\n");
    
    printf("Course Name [%s]: ", c->course_name);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.course_name, trim_whitespace(buffer), MAX_COURSE_NAME_LENGTH);
    }
    
    printf("Credits [%d]: ", c->credits);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        int credits = atoi(trim_whitespace(buffer));
        if (validate_credits(credits)) {
            updated.credits = credits;
        }
    }
    
    printf("Capacity [%d]: ", c->capacity);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        int capacity = atoi(trim_whitespace(buffer));
        if (validate_capacity(capacity)) {
            updated.capacity = capacity;
        }
    }
    
    if (edit_course(&data->courses, id, &updated) == SUCCESS) {
        printf("Course updated successfully.\n");
        data->data_modified = 1;
    }
}

void handle_delete_course(SystemData *data) {
    printf("\n--- Delete Course ---\n");
    
    int id = get_int_input("Enter Course ID to delete: ", 1, 99999);
    
    Course *c = find_course_by_id(&data->courses, id);
    if (c == NULL) {
        printf("Error: Course not found.\n");
        return;
    }
    
    display_course(c);
    
    if (!confirm_action("Are you sure?")) {
        printf("Deletion cancelled.\n");
        return;
    }
    
    if (delete_course(&data->courses, id) == SUCCESS) {
        printf("Course deleted successfully.\n");
        data->data_modified = 1;
    }
}

void handle_search_course(SystemData *data) {
    printf("\n--- Search Course ---\n");
    printf("1. Search by ID\n");
    printf("2. Search by Code\n");
    printf("3. Search by Name\n");
    
    int choice = get_int_input("Enter choice: ", 1, 3);
    
    if (choice == 1) {
        int id = get_int_input("Enter Course ID: ", 1, 99999);
        Course *c = find_course_by_id(&data->courses, id);
        if (c != NULL) {
            display_course(c);
        } else {
            printf("Course not found.\n");
        }
    } else if (choice == 2) {
        char code[MAX_COURSE_CODE_LENGTH];
        get_string_input("Enter Course Code: ", code, MAX_COURSE_CODE_LENGTH);
        
        Course *c = find_course_by_code(&data->courses, code);
        if (c != NULL) {
            display_course(c);
        } else {
            printf("Course not found.\n");
        }
    } else if (choice == 3) {
        char name[MAX_COURSE_NAME_LENGTH];
        get_string_input("Enter name to search: ", name, MAX_COURSE_NAME_LENGTH);
        
        Course *results[20];
        int count = find_courses_by_name(&data->courses, name, results, 20);
        
        if (count > 0) {
            printf("\nFound %d course(s):\n", count);
            for (int i = 0; i < count; i++) {
                display_course_brief(results[i]);
            }
        } else {
            printf("No courses found.\n");
        }
    }
}

void handle_display_course(SystemData *data) {
    printf("\n--- Display Course Details ---\n");
    
    int id = get_int_input("Enter Course ID: ", 1, 99999);
    
    Course *c = find_course_by_id(&data->courses, id);
    if (c == NULL) {
        printf("Error: Course not found.\n");
        return;
    }
    
    display_course(c);
}

void handle_course_prerequisites(SystemData *data) {
    printf("\n--- Manage Prerequisites ---\n");
    
    int id = get_int_input("Enter Course ID: ", 1, 99999);
    
    Course *c = find_course_by_id(&data->courses, id);
    if (c == NULL) {
        printf("Error: Course not found.\n");
        return;
    }
    
    printf("Course: %s - %s\n", c->course_code, c->course_name);
    printf("Current prerequisites: %s\n", 
           strlen(c->prerequisites) > 0 ? c->prerequisites : "None");
    
    printf("\n1. Add prerequisite\n");
    printf("2. Remove prerequisite\n");
    printf("0. Cancel\n");
    
    int choice = get_int_input("Enter choice: ", 0, 2);
    
    if (choice == 1) {
        char prereq[MAX_COURSE_CODE_LENGTH];
        get_string_input("Enter prerequisite course code: ", prereq, MAX_COURSE_CODE_LENGTH);
        
        if (add_prerequisite(c, prereq) == SUCCESS) {
            printf("Prerequisite added.\n");
            data->data_modified = 1;
        } else {
            printf("Failed to add prerequisite.\n");
        }
    } else if (choice == 2) {
        char prereq[MAX_COURSE_CODE_LENGTH];
        get_string_input("Enter prerequisite to remove: ", prereq, MAX_COURSE_CODE_LENGTH);
        
        if (remove_prerequisite(c, prereq) == SUCCESS) {
            printf("Prerequisite removed.\n");
            data->data_modified = 1;
        } else {
            printf("Prerequisite not found.\n");
        }
    }
}

/* ============================================
 * Professor Management Menu
 * ============================================ */

void professor_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("PROFESSOR MANAGEMENT");
        printf("1. Add New Professor\n");
        printf("2. Edit Professor\n");
        printf("3. Delete Professor\n");
        printf("4. Search Professor\n");
        printf("5. Display Professor Details\n");
        printf("6. List All Professors\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 6);
        
        switch (choice) {
            case 1: handle_add_professor(data); break;
            case 2: handle_edit_professor(data); break;
            case 3: handle_delete_professor(data); break;
            case 4: handle_search_professor(data); break;
            case 5: handle_display_professor(data); break;
            case 6: display_all_professors(&data->professors); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_add_professor(SystemData *data) {
    Professor prof;
    
    printf("\n--- Add New Professor ---\n");
    
    if (input_professor_data(&prof, 1) != SUCCESS) {
        printf("Error: Invalid input.\n");
        return;
    }
    
    int result = add_professor(&data->professors, &prof);
    if (result == SUCCESS) {
        printf("Professor added successfully.\n");
        data->data_modified = 1;
    } else {
        print_error(result, "adding professor");
    }
}

void handle_edit_professor(SystemData *data) {
    printf("\n--- Edit Professor ---\n");
    
    int id = get_int_input("Enter Professor ID to edit: ", 1, 99999);
    
    Professor *p = find_professor_by_id(&data->professors, id);
    if (p == NULL) {
        printf("Error: Professor not found.\n");
        return;
    }
    
    display_professor(p);
    
    Professor updated;
    copy_professor(&updated, p);
    
    char buffer[MAX_LINE_LENGTH];
    
    printf("\nEnter new information (press Enter to keep current):\n");
    
    printf("First Name [%s]: ", p->first_name);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.first_name, trim_whitespace(buffer), MAX_NAME_LENGTH);
    }
    
    printf("Last Name [%s]: ", p->last_name);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.last_name, trim_whitespace(buffer), MAX_NAME_LENGTH);
    }
    
    printf("Email [%s]: ", p->email);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        if (validate_email(trim_whitespace(buffer))) {
            safe_strcpy(updated.email, trim_whitespace(buffer), MAX_EMAIL_LENGTH);
        }
    }
    
    printf("Phone [%s]: ", p->phone);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        if (validate_phone(trim_whitespace(buffer))) {
            safe_strcpy(updated.phone, trim_whitespace(buffer), MAX_PHONE_LENGTH);
        }
    }
    
    printf("Office [%s]: ", p->office);
    if (fgets(buffer, sizeof(buffer), stdin) && strlen(trim_whitespace(buffer)) > 0) {
        safe_strcpy(updated.office, trim_whitespace(buffer), MAX_OFFICE_LENGTH);
    }
    
    if (edit_professor(&data->professors, id, &updated) == SUCCESS) {
        printf("Professor updated successfully.\n");
        data->data_modified = 1;
    }
}

void handle_delete_professor(SystemData *data) {
    printf("\n--- Delete Professor ---\n");
    
    int id = get_int_input("Enter Professor ID: ", 1, 99999);
    
    Professor *p = find_professor_by_id(&data->professors, id);
    if (p == NULL) {
        printf("Error: Professor not found.\n");
        return;
    }
    
    display_professor(p);
    
    if (!confirm_action("Are you sure?")) {
        printf("Deletion cancelled.\n");
        return;
    }
    
    if (delete_professor(&data->professors, id) == SUCCESS) {
        printf("Professor deleted successfully.\n");
        data->data_modified = 1;
    }
}

void handle_search_professor(SystemData *data) {
    printf("\n--- Search Professor ---\n");
    printf("1. Search by ID\n");
    printf("2. Search by Name\n");
    
    int choice = get_int_input("Enter choice: ", 1, 2);
    
    if (choice == 1) {
        int id = get_int_input("Enter Professor ID: ", 1, 99999);
        Professor *p = find_professor_by_id(&data->professors, id);
        if (p != NULL) {
            display_professor(p);
        } else {
            printf("Professor not found.\n");
        }
    } else if (choice == 2) {
        char name[MAX_NAME_LENGTH];
        get_string_input("Enter name to search: ", name, MAX_NAME_LENGTH);
        
        Professor *results[20];
        int count = find_professors_by_name(&data->professors, name, results, 20);
        
        if (count > 0) {
            printf("\nFound %d professor(s):\n", count);
            for (int i = 0; i < count; i++) {
                display_professor_brief(results[i]);
            }
        } else {
            printf("No professors found.\n");
        }
    }
}

void handle_display_professor(SystemData *data) {
    printf("\n--- Display Professor Details ---\n");
    
    int id = get_int_input("Enter Professor ID: ", 1, 99999);
    
    Professor *p = find_professor_by_id(&data->professors, id);
    if (p == NULL) {
        printf("Error: Professor not found.\n");
        return;
    }
    
    display_professor(p);
}

/* ============================================
 * Enrollment Management Menu
 * ============================================ */

void enrollment_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("ENROLLMENT MANAGEMENT");
        printf("1. Enroll Student in Course\n");
        printf("2. Drop Student from Course\n");
        printf("3. View Student Enrollments\n");
        printf("4. View Course Roster\n");
        printf("5. List All Enrollments\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 5);
        
        switch (choice) {
            case 1: handle_enroll_student(data); break;
            case 2: handle_drop_student(data); break;
            case 3: handle_display_enrollments(data); break;
            case 4: handle_display_roster(data); break;
            case 5: display_all_enrollments(&data->enrollments); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_enroll_student(SystemData *data) {
    printf("\n--- Enroll Student ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    int professor_id = get_int_input("Enter Professor ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester (e.g., 2024-FALL): ", semester, MAX_SEMESTER_LENGTH);
    
    int result = enroll_student(&data->enrollments, &data->students,
                                &data->courses, &data->professors,
                                student_id, course_id, professor_id, semester);
    
    if (result == SUCCESS) {
        printf("Enrollment successful.\n");
        data->data_modified = 1;
    } else if (result == ERROR_PREREQUISITE_NOT_MET) {
        printf("Error: Prerequisites not met.\n");
        char missing[10][MAX_COURSE_CODE_LENGTH];
        int num = get_missing_prerequisites(&data->enrollments, &data->courses,
                                            student_id, course_id, missing, 10);
        if (num > 0) {
            printf("Missing prerequisites: ");
            for (int i = 0; i < num; i++) {
                printf("%s ", missing[i]);
            }
            printf("\n");
        }
    } else {
        print_error(result, "enrolling student");
    }
}

void handle_drop_student(SystemData *data) {
    printf("\n--- Drop Student ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester: ", semester, MAX_SEMESTER_LENGTH);
    
    int result = drop_student(&data->enrollments, student_id, course_id, semester);
    
    if (result == SUCCESS) {
        printf("Student dropped successfully.\n");
        data->data_modified = 1;
    } else {
        print_error(result, "dropping student");
    }
}

void handle_display_enrollments(SystemData *data) {
    printf("\n--- View Student Enrollments ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    display_student_enrollments(&data->enrollments, &data->students, 
                                &data->courses, student_id);
}

void handle_display_roster(SystemData *data) {
    printf("\n--- View Course Roster ---\n");
    
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester: ", semester, MAX_SEMESTER_LENGTH);
    
    display_course_roster(&data->enrollments, &data->students,
                          &data->courses, course_id, semester);
}

/* ============================================
 * Grade Management Menu
 * ============================================ */

void grade_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("GRADE MANAGEMENT");
        printf("1. Record Grade\n");
        printf("2. Update Grade\n");
        printf("3. View Course Statistics\n");
        printf("4. View Grade Distribution\n");
        printf("5. List All Grades\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 5);
        
        switch (choice) {
            case 1: handle_record_grade(data); break;
            case 2: handle_update_grade(data); break;
            case 3: handle_course_statistics(data); break;
            case 4: handle_grade_distribution(data); break;
            case 5: display_all_grades(&data->grades); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_record_grade(SystemData *data) {
    printf("\n--- Record Grade ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester: ", semester, MAX_SEMESTER_LENGTH);
    
    char letter[5];
    get_string_input("Enter Letter Grade (A, A-, B+, etc.): ", letter, 5);
    
    double numeric = get_double_input("Enter Numeric Grade (0-100): ", 0.0, 100.0);
    
    int result = record_grade(&data->grades, &data->enrollments,
                              student_id, course_id, semester, letter, numeric);
    
    if (result == SUCCESS) {
        printf("Grade recorded successfully.\n");
        recalculate_student_gpa(&data->grades, &data->courses, &data->students, student_id);
        data->data_modified = 1;
    } else {
        print_error(result, "recording grade");
    }
}

void handle_update_grade(SystemData *data) {
    printf("\n--- Update Grade ---\n");
    
    int grade_id = get_int_input("Enter Grade ID: ", 1, 99999);
    
    Grade *g = find_grade_by_id(&data->grades, grade_id);
    if (g == NULL) {
        printf("Error: Grade not found.\n");
        return;
    }
    
    display_grade(g);
    
    char letter[5];
    get_string_input("Enter New Letter Grade: ", letter, 5);
    
    double numeric = get_double_input("Enter New Numeric Grade: ", 0.0, 100.0);
    
    int result = update_grade(&data->grades, grade_id, letter, numeric);
    
    if (result == SUCCESS) {
        printf("Grade updated successfully.\n");
        recalculate_student_gpa(&data->grades, &data->courses, &data->students, g->student_id);
        data->data_modified = 1;
    } else {
        print_error(result, "updating grade");
    }
}

void handle_course_statistics(SystemData *data) {
    printf("\n--- Course Statistics ---\n");
    
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester (or press Enter for all): ", semester, MAX_SEMESTER_LENGTH);
    
    CourseStats stats;
    const char *sem = strlen(semester) > 0 ? semester : NULL;
    
    if (calculate_course_stats(&data->grades, course_id, sem, &stats) == SUCCESS) {
        display_course_stats(&stats);
    } else {
        printf("No grades found for this course.\n");
    }
}

void handle_grade_distribution(SystemData *data) {
    printf("\n--- Grade Distribution ---\n");
    
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester (or press Enter for all): ", semester, MAX_SEMESTER_LENGTH);
    
    int distribution[12];
    const char *sem = strlen(semester) > 0 ? semester : NULL;
    
    int total = get_grade_distribution(&data->grades, course_id, sem, distribution);
    
    if (total > 0) {
        display_grade_distribution(distribution);
        printf("\nTotal grades: %d\n", total);
    } else {
        printf("No grades found for this course.\n");
    }
}

/* ============================================
 * Reports Menu
 * ============================================ */

void reports_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("REPORTS");
        printf("1. Student Transcript\n");
        printf("2. Course Roster\n");
        printf("3. Professor Course Load\n");
        printf("4. Grade Statistics\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 4);
        
        switch (choice) {
            case 1: handle_student_transcript(data); break;
            case 2: handle_course_roster_report(data); break;
            case 3: handle_professor_load_report(data); break;
            case 4: handle_grade_statistics_report(data); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_student_transcript(SystemData *data) {
    printf("\n--- Student Transcript ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    display_transcript(&data->grades, &data->students, &data->courses, student_id);
}

void handle_course_roster_report(SystemData *data) {
    printf("\n--- Course Roster Report ---\n");
    
    int course_id = get_int_input("Enter Course ID: ", 1, 99999);
    
    char semester[MAX_SEMESTER_LENGTH];
    get_string_input("Enter Semester: ", semester, MAX_SEMESTER_LENGTH);
    
    display_course_roster(&data->enrollments, &data->students,
                          &data->courses, course_id, semester);
}

void handle_professor_load_report(SystemData *data) {
    printf("\n--- Professor Course Load ---\n");
    
    int professor_id = get_int_input("Enter Professor ID: ", 1, 99999);
    
    Professor *p = find_professor_by_id(&data->professors, professor_id);
    if (p == NULL) {
        printf("Professor not found.\n");
        return;
    }
    
    printf("\nCourse Load for %s %s:\n", p->first_name, p->last_name);
    print_line(50, '-');
    
    Enrollment *results[100];
    int count = find_enrollments_by_professor(&data->enrollments, professor_id, results, 100);
    
    if (count == 0) {
        printf("No courses assigned.\n");
        return;
    }
    
    /* Count unique course-semester combinations */
    int unique_count = 0;
    for (int i = 0; i < count; i++) {
        int is_unique = 1;
        for (int j = 0; j < i; j++) {
            if (results[i]->course_id == results[j]->course_id &&
                strcmp(results[i]->semester, results[j]->semester) == 0) {
                is_unique = 0;
                break;
            }
        }
        if (is_unique) {
            Course *c = find_course_by_id(&data->courses, results[i]->course_id);
            if (c != NULL) {
                int enrolled = get_course_enrollment_count(&data->enrollments, 
                                                           c->course_id, results[i]->semester);
                printf("%s - %s (%s): %d students\n", 
                       c->course_code, c->course_name, results[i]->semester, enrolled);
                unique_count++;
            }
        }
    }
    
    printf("\nTotal courses: %d\n", unique_count);
}

void handle_grade_statistics_report(SystemData *data) {
    handle_course_statistics(data);
}

/* ============================================
 * System Options Menu
 * ============================================ */

void system_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("SYSTEM OPTIONS");
        printf("1. Save All Data\n");
        printf("2. Load All Data\n");
        printf("3. Create Backup\n");
        printf("4. System Statistics\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 4);
        
        switch (choice) {
            case 1: handle_save_data(data); break;
            case 2: handle_load_data(data); break;
            case 3: handle_backup_data(data); break;
            case 4: handle_system_statistics(data); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_save_data(SystemData *data) {
    system_save_data(data);
}

void handle_load_data(SystemData *data) {
    if (data->data_modified) {
        if (!confirm_action("Loading will overwrite unsaved changes. Continue?")) {
            return;
        }
    }
    
    /* Clear existing data */
    student_list_free(&data->students);
    course_list_free(&data->courses);
    professor_list_free(&data->professors);
    enrollment_list_free(&data->enrollments);
    grade_list_free(&data->grades);
    
    /* Reinitialize */
    student_list_init(&data->students);
    course_list_init(&data->courses);
    professor_list_init(&data->professors);
    enrollment_list_init(&data->enrollments);
    grade_list_init(&data->grades);
    
    system_load_data(data);
    printf("Data loaded successfully.\n");
}

void handle_backup_data(SystemData *data) {
    system_backup_data(data);
}

void handle_system_statistics(SystemData *data) {
    printf("\n--- System Statistics ---\n");
    print_line(40, '-');
    printf("Total Students:    %d\n", get_student_count(&data->students));
    printf("Total Courses:     %d\n", get_course_count(&data->courses));
    printf("Total Professors:  %d\n", get_professor_count(&data->professors));
    printf("Total Enrollments: %d\n", get_enrollment_count(&data->enrollments));
    printf("Total Grades:      %d\n", get_grade_count(&data->grades));
    print_line(40, '-');
}

/* ============================================
 * Curriculum Management Menu (Bonus)
 * ============================================ */

/* Degree requirements for Computer Science */
typedef struct {
    char course_code[MAX_COURSE_CODE_LENGTH];
    int required;  /* 1 = required, 0 = elective */
} DegreeRequirement;

static DegreeRequirement cs_requirements[] = {
    {"CS101", 1}, {"CS102", 1}, {"CS201", 1}, {"CS202", 1},
    {"CS301", 1}, {"CS302", 1}, {"CS303", 1},
    {"MATH101", 1}, {"MATH102", 1}, {"MATH201", 1}, {"MATH202", 1},
    {"PHY101", 1}, {"PHY102", 1}
};
static int cs_req_count = 13;
static int cs_min_credits = 120;

void curriculum_menu(SystemData *data) {
    int choice;
    
    while (1) {
        display_submenu_header("CURRICULUM MANAGEMENT");
        printf("1. View Degree Requirements\n");
        printf("2. Check Student Progress\n");
        printf("3. View Remaining Requirements\n");
        printf("4. Graduation Check\n");
        printf("0. Back to Main Menu\n");
        print_line(40, '-');
        
        choice = get_int_input("Enter your choice: ", 0, 4);
        
        switch (choice) {
            case 1: handle_view_requirements(data); break;
            case 2: handle_check_progress(data); break;
            case 3: handle_remaining_requirements(data); break;
            case 4: handle_graduation_check(data); break;
            case 0: return;
        }
        press_enter_to_continue();
    }
}

void handle_view_requirements(SystemData *data) {
    printf("\n--- Degree Requirements (Computer Science) ---\n");
    print_line(50, '-');
    printf("Required Courses:\n");
    
    for (int i = 0; i < cs_req_count; i++) {
        Course *c = find_course_by_code(&data->courses, cs_requirements[i].course_code);
        if (c != NULL) {
            printf("  %s - %s (%d credits)\n", c->course_code, c->course_name, c->credits);
        } else {
            printf("  %s (not in catalog)\n", cs_requirements[i].course_code);
        }
    }
    
    printf("\nMinimum Total Credits: %d\n", cs_min_credits);
}

void handle_check_progress(SystemData *data) {
    printf("\n--- Check Student Progress ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    
    Student *s = find_student_by_id(&data->students, student_id);
    if (s == NULL) {
        printf("Student not found.\n");
        return;
    }
    
    printf("\nProgress for %s %s:\n", s->first_name, s->last_name);
    print_line(50, '-');
    
    int completed = 0;
    int total_credits = get_total_credits(&data->grades, &data->courses, student_id);
    
    for (int i = 0; i < cs_req_count; i++) {
        Course *c = find_course_by_code(&data->courses, cs_requirements[i].course_code);
        if (c != NULL && has_completed_course(&data->enrollments, student_id, c->course_id)) {
            printf("  [X] %s\n", cs_requirements[i].course_code);
            completed++;
        } else {
            printf("  [ ] %s\n", cs_requirements[i].course_code);
        }
    }
    
    printf("\nRequired courses completed: %d/%d\n", completed, cs_req_count);
    printf("Credits earned: %d/%d\n", total_credits, cs_min_credits);
    printf("Progress: %.1f%%\n", (completed * 100.0) / cs_req_count);
}

void handle_remaining_requirements(SystemData *data) {
    printf("\n--- Remaining Requirements ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    
    Student *s = find_student_by_id(&data->students, student_id);
    if (s == NULL) {
        printf("Student not found.\n");
        return;
    }
    
    printf("\nRemaining courses for %s %s:\n", s->first_name, s->last_name);
    print_line(50, '-');
    
    int remaining = 0;
    
    for (int i = 0; i < cs_req_count; i++) {
        Course *c = find_course_by_code(&data->courses, cs_requirements[i].course_code);
        if (c == NULL || !has_completed_course(&data->enrollments, student_id, c->course_id)) {
            printf("  - %s\n", cs_requirements[i].course_code);
            remaining++;
        }
    }
    
    if (remaining == 0) {
        printf("  All required courses completed!\n");
    } else {
        printf("\nCourses remaining: %d\n", remaining);
    }
    
    int total_credits = get_total_credits(&data->grades, &data->courses, student_id);
    int credits_needed = cs_min_credits - total_credits;
    if (credits_needed > 0) {
        printf("Additional credits needed: %d\n", credits_needed);
    }
}

void handle_graduation_check(SystemData *data) {
    printf("\n--- Graduation Eligibility Check ---\n");
    
    int student_id = get_int_input("Enter Student ID: ", 2000001, 2099999);
    
    Student *s = find_student_by_id(&data->students, student_id);
    if (s == NULL) {
        printf("Student not found.\n");
        return;
    }
    
    printf("\nGraduation Check for %s %s:\n", s->first_name, s->last_name);
    print_line(50, '-');
    
    /* Check required courses */
    int completed = 0;
    for (int i = 0; i < cs_req_count; i++) {
        Course *c = find_course_by_code(&data->courses, cs_requirements[i].course_code);
        if (c != NULL && has_completed_course(&data->enrollments, student_id, c->course_id)) {
            completed++;
        }
    }
    
    int total_credits = get_total_credits(&data->grades, &data->courses, student_id);
    double gpa = calculate_student_gpa(&data->grades, &data->courses, student_id);
    
    printf("Required Courses: %d/%d ", completed, cs_req_count);
    printf("%s\n", completed >= cs_req_count ? "[PASS]" : "[INCOMPLETE]");
    
    printf("Total Credits:    %d/%d ", total_credits, cs_min_credits);
    printf("%s\n", total_credits >= cs_min_credits ? "[PASS]" : "[INCOMPLETE]");
    
    printf("GPA:              %.2f/2.00 ", gpa);
    printf("%s\n", gpa >= 2.0 ? "[PASS]" : "[BELOW MINIMUM]");
    
    print_line(50, '-');
    
    if (completed >= cs_req_count && total_credits >= cs_min_credits && gpa >= 2.0) {
        printf("\n*** ELIGIBLE FOR GRADUATION ***\n");
    } else {
        printf("\n*** NOT YET ELIGIBLE FOR GRADUATION ***\n");
    }
}
