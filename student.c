/*
 * student.c
 * Student Management Implementation for Student Information System
 * 

 */

#include "student.h"

/* Initial capacity for student list */
#define INITIAL_CAPACITY 100

/* ============================================
 * Student List Management Functions
 * ============================================ */

int student_list_init(StudentList *list) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    list->students = (Student *)malloc(INITIAL_CAPACITY * sizeof(Student));
    if (list->students == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
    return SUCCESS;
}

void student_list_free(StudentList *list) {
    if (list != NULL && list->students != NULL) {
        free(list->students);
        list->students = NULL;
        list->count = 0;
        list->capacity = 0;
    }
}

int student_list_expand(StudentList *list) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    int new_capacity = list->capacity * 2;
    Student *new_students = (Student *)realloc(list->students, 
                                               new_capacity * sizeof(Student));
    if (new_students == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    list->students = new_students;
    list->capacity = new_capacity;
    return SUCCESS;
}

/* ============================================
 * CRUD Operations
 * ============================================ */

int add_student(StudentList *list, const Student *student) {
    if (list == NULL || student == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    /* Check for duplicate ID */
    if (student_exists(list, student->student_id)) {
        return ERROR_DUPLICATE_ENTRY;
    }
    
    /* Expand if necessary */
    if (list->count >= list->capacity) {
        int result = student_list_expand(list);
        if (result != SUCCESS) {
            return result;
        }
    }
    
    /* Copy student to list */
    copy_student(&list->students[list->count], student);
    list->count++;
    
    return SUCCESS;
}

int edit_student(StudentList *list, int student_id, const Student *updated) {
    if (list == NULL || updated == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    Student *student = find_student_by_id(list, student_id);
    if (student == NULL) {
        return ERROR_NOT_FOUND;
    }
    
    /* Update fields (keep original ID) */
    int original_id = student->student_id;
    copy_student(student, updated);
    student->student_id = original_id;
    
    return SUCCESS;
}

int delete_student(StudentList *list, int student_id) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (list->students[i].student_id == student_id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        return ERROR_NOT_FOUND;
    }
    
    /* Shift remaining students */
    for (int i = index; i < list->count - 1; i++) {
        copy_student(&list->students[i], &list->students[i + 1]);
    }
    
    list->count--;
    return SUCCESS;
}

/* ============================================
 * Search Functions
 * ============================================ */

Student *find_student_by_id(StudentList *list, int student_id) {
    if (list == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (list->students[i].student_id == student_id) {
            return &list->students[i];
        }
    }
    
    return NULL;
}

int find_students_by_name(StudentList *list, const char *name,
                          Student **results, int max_results) {
    if (list == NULL || name == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    char search_lower[MAX_NAME_LENGTH];
    safe_strcpy(search_lower, name, MAX_NAME_LENGTH);
    to_lowercase(search_lower);
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        char first_lower[MAX_NAME_LENGTH];
        char last_lower[MAX_NAME_LENGTH];
        
        safe_strcpy(first_lower, list->students[i].first_name, MAX_NAME_LENGTH);
        safe_strcpy(last_lower, list->students[i].last_name, MAX_NAME_LENGTH);
        to_lowercase(first_lower);
        to_lowercase(last_lower);
        
        if (strstr(first_lower, search_lower) != NULL ||
            strstr(last_lower, search_lower) != NULL) {
            results[count++] = &list->students[i];
        }
    }
    
    return count;
}

Student *find_student_by_email(StudentList *list, const char *email) {
    if (list == NULL || email == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->students[i].email, email) == 0) {
            return &list->students[i];
        }
    }
    
    return NULL;
}

int find_students_by_major(StudentList *list, const char *major,
                           Student **results, int max_results) {
    if (list == NULL || major == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    char search_lower[MAX_DEPARTMENT_LENGTH];
    safe_strcpy(search_lower, major, MAX_DEPARTMENT_LENGTH);
    to_lowercase(search_lower);
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        char major_lower[MAX_DEPARTMENT_LENGTH];
        safe_strcpy(major_lower, list->students[i].major, MAX_DEPARTMENT_LENGTH);
        to_lowercase(major_lower);
        
        if (strstr(major_lower, search_lower) != NULL) {
            results[count++] = &list->students[i];
        }
    }
    
    return count;
}

int find_students_by_year(StudentList *list, int year,
                          Student **results, int max_results) {
    if (list == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->students[i].enrollment_year == year) {
            results[count++] = &list->students[i];
        }
    }
    
    return count;
}

/* ============================================
 * Display Functions
 * ============================================ */

void display_student(const Student *student) {
    if (student == NULL) {
        printf("No student data to display.\n");
        return;
    }
    
    print_line(50, '=');
    printf("STUDENT DETAILS\n");
    print_line(50, '=');
    printf("Student ID:      %d\n", student->student_id);
    printf("Name:            %s %s\n", student->first_name, student->last_name);
    printf("Email:           %s\n", student->email);
    printf("Phone:           %s\n", student->phone);
    printf("Enrollment Year: %d\n", student->enrollment_year);
    printf("Major:           %s\n", student->major);
    printf("GPA:             %.2f\n", student->gpa);
    print_line(50, '=');
}

void display_all_students(const StudentList *list) {
    if (list == NULL || list->count == 0) {
        printf("No students to display.\n");
        return;
    }
    
    print_line(100, '=');
    printf("%-10s %-15s %-15s %-30s %-8s %.4s %s\n",
           "ID", "First Name", "Last Name", "Email", "Year", "GPA", "Major");
    print_line(100, '-');
    
    for (int i = 0; i < list->count; i++) {
        printf("%-10d %-15.15s %-15.15s %-30.30s %-8d %.2f %s\n",
               list->students[i].student_id,
               list->students[i].first_name,
               list->students[i].last_name,
               list->students[i].email,
               list->students[i].enrollment_year,
               list->students[i].gpa,
               list->students[i].major);
    }
    
    print_line(100, '=');
    printf("Total: %d students\n", list->count);
}

void display_student_brief(const Student *student) {
    if (student == NULL) {
        return;
    }
    printf("%d - %s %s (GPA: %.2f)\n",
           student->student_id, student->first_name,
           student->last_name, student->gpa);
}

/* ============================================
 * File I/O Functions
 * ============================================ */

int load_students(StudentList *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return ERROR_FILE_NOT_FOUND;
    }
    
    char line[MAX_LINE_LENGTH];
    char *fields[10];
    int line_num = 0;
    
    /* Skip header line */
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return SUCCESS; /* Empty file is OK */
    }
    line_num++;
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;
        
        int num_fields = parse_csv_line(line, fields, 10);
        if (num_fields < 8) {
            continue; /* Skip malformed lines */
        }
        
        Student student;
        student.student_id = atoi(fields[0]);
        safe_strcpy(student.first_name, fields[1], MAX_NAME_LENGTH);
        safe_strcpy(student.last_name, fields[2], MAX_NAME_LENGTH);
        safe_strcpy(student.email, fields[3], MAX_EMAIL_LENGTH);
        safe_strcpy(student.phone, fields[4], MAX_PHONE_LENGTH);
        student.enrollment_year = atoi(fields[5]);
        safe_strcpy(student.major, fields[6], MAX_DEPARTMENT_LENGTH);
        student.gpa = atof(fields[7]);
        
        add_student(list, &student);
    }
    
    fclose(fp);
    return SUCCESS;
}

int save_students(const StudentList *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return ERROR_FILE_WRITE;
    }
    
    /* Write header */
    fprintf(fp, "student_id,first_name,last_name,email,phone,enrollment_year,major,gpa\n");
    
    /* Write each student */
    for (int i = 0; i < list->count; i++) {
        fprintf(fp, "%d,%s,%s,%s,%s,%d,%s,%.2f\n",
                list->students[i].student_id,
                list->students[i].first_name,
                list->students[i].last_name,
                list->students[i].email,
                list->students[i].phone,
                list->students[i].enrollment_year,
                list->students[i].major,
                list->students[i].gpa);
    }
    
    fclose(fp);
    return SUCCESS;
}

/* ============================================
 * Validation Functions
 * ============================================ */

int validate_student(const Student *student) {
    if (student == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!validate_student_id(student->student_id)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(student->first_name) == 0 || strlen(student->last_name) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!validate_email(student->email)) {
        return ERROR_INVALID_FORMAT;
    }
    
    if (!validate_phone(student->phone)) {
        return ERROR_INVALID_FORMAT;
    }
    
    if (!validate_year(student->enrollment_year)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!validate_gpa(student->gpa)) {
        return ERROR_INVALID_INPUT;
    }
    
    return SUCCESS;
}

int student_exists(StudentList *list, int student_id) {
    return find_student_by_id(list, student_id) != NULL ? 1 : 0;
}

/* ============================================
 * GPA Functions
 * ============================================ */

int update_student_gpa(StudentList *list, int student_id, double new_gpa) {
    Student *student = find_student_by_id(list, student_id);
    if (student == NULL) {
        return ERROR_NOT_FOUND;
    }
    
    if (!validate_gpa(new_gpa)) {
        return ERROR_INVALID_INPUT;
    }
    
    student->gpa = new_gpa;
    return SUCCESS;
}

/* ============================================
 * Input Functions (Interactive)
 * ============================================ */

int input_student_data(Student *student, int is_new) {
    if (student == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (is_new) {
        student->student_id = get_int_input("Enter Student ID (e.g., 2024001): ", 
                                            2000001, 2099999);
        if (student->student_id < 0) {
            return ERROR_INVALID_INPUT;
        }
    }
    
    if (!get_string_input("Enter First Name: ", student->first_name, MAX_NAME_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Last Name: ", student->last_name, MAX_NAME_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    while (1) {
        if (!get_string_input("Enter Email: ", student->email, MAX_EMAIL_LENGTH)) {
            return ERROR_INVALID_INPUT;
        }
        if (validate_email(student->email)) {
            break;
        }
        printf("Error: Invalid email format. Must contain @ and domain.\n");
    }
    
    while (1) {
        if (!get_string_input("Enter Phone (XXX-XXXX): ", student->phone, MAX_PHONE_LENGTH)) {
            return ERROR_INVALID_INPUT;
        }
        if (validate_phone(student->phone)) {
            break;
        }
        printf("Error: Invalid phone format. Use XXX-XXXX format.\n");
    }
    
    student->enrollment_year = get_int_input("Enter Enrollment Year: ", 2000, 2099);
    if (student->enrollment_year < 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Major: ", student->major, MAX_DEPARTMENT_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (is_new) {
        student->gpa = 0.0; /* New students start with 0 GPA */
    }
    
    return SUCCESS;
}

/* ============================================
 * Utility Functions
 * ============================================ */

void copy_student(Student *dest, const Student *src) {
    if (dest == NULL || src == NULL) {
        return;
    }
    
    dest->student_id = src->student_id;
    safe_strcpy(dest->first_name, src->first_name, MAX_NAME_LENGTH);
    safe_strcpy(dest->last_name, src->last_name, MAX_NAME_LENGTH);
    safe_strcpy(dest->email, src->email, MAX_EMAIL_LENGTH);
    safe_strcpy(dest->phone, src->phone, MAX_PHONE_LENGTH);
    dest->enrollment_year = src->enrollment_year;
    safe_strcpy(dest->major, src->major, MAX_DEPARTMENT_LENGTH);
    dest->gpa = src->gpa;
}

int generate_student_id(StudentList *list, int year) {
    if (list == NULL || year < 2000 || year > 2099) {
        return -1;
    }
    
    int base_id = year * 1000;
    int max_seq = 0;
    
    for (int i = 0; i < list->count; i++) {
        int id = list->students[i].student_id;
        if (id / 1000 == year) {
            int seq = id % 1000;
            if (seq > max_seq) {
                max_seq = seq;
            }
        }
    }
    
    if (max_seq >= 999) {
        return -1; /* No more IDs available for this year */
    }
    
    return base_id + max_seq + 1;
}

int get_student_count(const StudentList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->count;
}
