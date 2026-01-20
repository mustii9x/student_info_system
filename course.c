/*
 * course.c
 * Course Management Implementation for Student Information System
 */

#include "course.h"

/* Initial capacity for course list */
#define INITIAL_CAPACITY 50

/* ============================================
 * Course List Management Functions
 * ============================================ */

int course_list_init(CourseList *list) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    list->courses = (Course *)malloc(INITIAL_CAPACITY * sizeof(Course));
    if (list->courses == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
    return SUCCESS;
}

void course_list_free(CourseList *list) {
    if (list != NULL && list->courses != NULL) {
        free(list->courses);
        list->courses = NULL;
        list->count = 0;
        list->capacity = 0;
    }
}

int course_list_expand(CourseList *list) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    int new_capacity = list->capacity * 2;
    Course *new_courses = (Course *)realloc(list->courses,
                                            new_capacity * sizeof(Course));
    if (new_courses == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    list->courses = new_courses;
    list->capacity = new_capacity;
    return SUCCESS;
}

/* ============================================
 * CRUD Operations
 * ============================================ */

int add_course(CourseList *list, const Course *course) {
    if (list == NULL || course == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    /* Check for duplicate ID */
    if (course_exists(list, course->course_id)) {
        return ERROR_DUPLICATE_ENTRY;
    }
    
    /* Check for duplicate code */
    if (course_code_exists(list, course->course_code)) {
        return ERROR_DUPLICATE_ENTRY;
    }
    
    /* Expand if necessary */
    if (list->count >= list->capacity) {
        int result = course_list_expand(list);
        if (result != SUCCESS) {
            return result;
        }
    }
    
    /* Copy course to list */
    copy_course(&list->courses[list->count], course);
    list->count++;
    
    return SUCCESS;
}

int edit_course(CourseList *list, int course_id, const Course *updated) {
    if (list == NULL || updated == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    Course *course = find_course_by_id(list, course_id);
    if (course == NULL) {
        return ERROR_NOT_FOUND;
    }
    
    /* Update fields (keep original ID) */
    int original_id = course->course_id;
    char original_code[MAX_COURSE_CODE_LENGTH];
    safe_strcpy(original_code, course->course_code, MAX_COURSE_CODE_LENGTH);
    
    copy_course(course, updated);
    course->course_id = original_id;
    safe_strcpy(course->course_code, original_code, MAX_COURSE_CODE_LENGTH);
    
    return SUCCESS;
}

int delete_course(CourseList *list, int course_id) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (list->courses[i].course_id == course_id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        return ERROR_NOT_FOUND;
    }
    
    /* Shift remaining courses */
    for (int i = index; i < list->count - 1; i++) {
        copy_course(&list->courses[i], &list->courses[i + 1]);
    }
    
    list->count--;
    return SUCCESS;
}

/* ============================================
 * Search Functions
 * ============================================ */

Course *find_course_by_id(CourseList *list, int course_id) {
    if (list == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (list->courses[i].course_id == course_id) {
            return &list->courses[i];
        }
    }
    
    return NULL;
}

Course *find_course_by_code(CourseList *list, const char *course_code) {
    if (list == NULL || course_code == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->courses[i].course_code, course_code) == 0) {
            return &list->courses[i];
        }
    }
    
    return NULL;
}

int find_courses_by_name(CourseList *list, const char *name,
                         Course **results, int max_results) {
    if (list == NULL || name == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    char search_lower[MAX_COURSE_NAME_LENGTH];
    safe_strcpy(search_lower, name, MAX_COURSE_NAME_LENGTH);
    to_lowercase(search_lower);
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        char name_lower[MAX_COURSE_NAME_LENGTH];
        safe_strcpy(name_lower, list->courses[i].course_name, MAX_COURSE_NAME_LENGTH);
        to_lowercase(name_lower);
        
        if (strstr(name_lower, search_lower) != NULL) {
            results[count++] = &list->courses[i];
        }
    }
    
    return count;
}

int find_courses_by_department(CourseList *list, const char *department,
                               Course **results, int max_results) {
    if (list == NULL || department == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    char search_lower[MAX_DEPARTMENT_LENGTH];
    safe_strcpy(search_lower, department, MAX_DEPARTMENT_LENGTH);
    to_lowercase(search_lower);
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        char dept_lower[MAX_DEPARTMENT_LENGTH];
        safe_strcpy(dept_lower, list->courses[i].department, MAX_DEPARTMENT_LENGTH);
        to_lowercase(dept_lower);
        
        if (strstr(dept_lower, search_lower) != NULL) {
            results[count++] = &list->courses[i];
        }
    }
    
    return count;
}

/* ============================================
 * Prerequisite Functions
 * ============================================ */

int get_prerequisites(const Course *course, char prereq_codes[][MAX_COURSE_CODE_LENGTH],
                      int max_prereqs) {
    if (course == NULL || prereq_codes == NULL || max_prereqs <= 0) {
        return 0;
    }
    
    if (strlen(course->prerequisites) == 0) {
        return 0;
    }
    
    int count = 0;
    char prereqs_copy[MAX_PREREQUISITES_LENGTH];
    safe_strcpy(prereqs_copy, course->prerequisites, MAX_PREREQUISITES_LENGTH);
    
    char *token = strtok(prereqs_copy, ",");
    while (token != NULL && count < max_prereqs) {
        char *trimmed = trim_whitespace(token);
        if (strlen(trimmed) > 0) {
            safe_strcpy(prereq_codes[count], trimmed, MAX_COURSE_CODE_LENGTH);
            count++;
        }
        token = strtok(NULL, ",");
    }
    
    return count;
}

void set_prerequisites(Course *course, char prereq_codes[][MAX_COURSE_CODE_LENGTH],
                       int num_prereqs) {
    if (course == NULL) {
        return;
    }
    
    course->prerequisites[0] = '\0';
    
    for (int i = 0; i < num_prereqs; i++) {
        if (i > 0) {
            strcat(course->prerequisites, ",");
        }
        strcat(course->prerequisites, prereq_codes[i]);
    }
}

int add_prerequisite(Course *course, const char *prereq_code) {
    if (course == NULL || prereq_code == NULL || strlen(prereq_code) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    /* Check if already exists */
    if (is_prerequisite(course, prereq_code)) {
        return ERROR_DUPLICATE_ENTRY;
    }
    
    /* Add to prerequisites */
    if (strlen(course->prerequisites) > 0) {
        strcat(course->prerequisites, ",");
    }
    strcat(course->prerequisites, prereq_code);
    
    return SUCCESS;
}

int remove_prerequisite(Course *course, const char *prereq_code) {
    if (course == NULL || prereq_code == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!is_prerequisite(course, prereq_code)) {
        return ERROR_NOT_FOUND;
    }
    
    /* Get all prerequisites */
    char prereqs[MAX_PREREQUISITES][MAX_COURSE_CODE_LENGTH];
    int num_prereqs = get_prerequisites(course, prereqs, MAX_PREREQUISITES);
    
    /* Rebuild without the removed one */
    course->prerequisites[0] = '\0';
    int first = 1;
    
    for (int i = 0; i < num_prereqs; i++) {
        if (strcmp(prereqs[i], prereq_code) != 0) {
            if (!first) {
                strcat(course->prerequisites, ",");
            }
            strcat(course->prerequisites, prereqs[i]);
            first = 0;
        }
    }
    
    return SUCCESS;
}

int is_prerequisite(const Course *course, const char *prereq_code) {
    if (course == NULL || prereq_code == NULL) {
        return 0;
    }
    
    char prereqs[MAX_PREREQUISITES][MAX_COURSE_CODE_LENGTH];
    int num_prereqs = get_prerequisites(course, prereqs, MAX_PREREQUISITES);
    
    for (int i = 0; i < num_prereqs; i++) {
        if (strcmp(prereqs[i], prereq_code) == 0) {
            return 1;
        }
    }
    
    return 0;
}

/* ============================================
 * Display Functions
 * ============================================ */

void display_course(const Course *course) {
    if (course == NULL) {
        printf("No course data to display.\n");
        return;
    }
    
    print_line(50, '=');
    printf("COURSE DETAILS\n");
    print_line(50, '=');
    printf("Course ID:      %d\n", course->course_id);
    printf("Course Code:    %s\n", course->course_code);
    printf("Course Name:    %s\n", course->course_name);
    printf("Credits:        %d\n", course->credits);
    printf("Capacity:       %d\n", course->capacity);
    printf("Department:     %s\n", course->department);
    printf("Prerequisites:  %s\n", 
           strlen(course->prerequisites) > 0 ? course->prerequisites : "None");
    print_line(50, '=');
}

void display_all_courses(const CourseList *list) {
    if (list == NULL || list->count == 0) {
        printf("No courses to display.\n");
        return;
    }
    
    print_line(95, '=');
    printf("%-6s %-8s %-30s %-4s %-5s %-25s %s\n",
           "ID", "Code", "Name", "Cr", "Cap", "Department", "Prerequisites");
    print_line(95, '-');
    
    for (int i = 0; i < list->count; i++) {
        printf("%-6d %-8s %-30.30s %-4d %-5d %-25.25s %s\n",
               list->courses[i].course_id,
               list->courses[i].course_code,
               list->courses[i].course_name,
               list->courses[i].credits,
               list->courses[i].capacity,
               list->courses[i].department,
               strlen(list->courses[i].prerequisites) > 0 ? 
                   list->courses[i].prerequisites : "-");
    }
    
    print_line(95, '=');
    printf("Total: %d courses\n", list->count);
}

void display_course_brief(const Course *course) {
    if (course == NULL) {
        return;
    }
    printf("%s - %s (%d credits)\n",
           course->course_code, course->course_name, course->credits);
}

/* ============================================
 * File I/O Functions
 * ============================================ */

int load_courses(CourseList *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return ERROR_FILE_NOT_FOUND;
    }
    
    char line[MAX_LINE_LENGTH];
    char *fields[10];
    
    /* Skip header line */
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return SUCCESS;
    }
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        int num_fields = parse_csv_line(line, fields, 10);
        if (num_fields < 6) {
            continue;
        }
        
        Course course;
        course.course_id = atoi(fields[0]);
        safe_strcpy(course.course_code, fields[1], MAX_COURSE_CODE_LENGTH);
        safe_strcpy(course.course_name, fields[2], MAX_COURSE_NAME_LENGTH);
        course.credits = atoi(fields[3]);
        course.capacity = atoi(fields[4]);
        safe_strcpy(course.department, fields[5], MAX_DEPARTMENT_LENGTH);
        
        if (num_fields >= 7 && fields[6] != NULL) {
            safe_strcpy(course.prerequisites, fields[6], MAX_PREREQUISITES_LENGTH);
        } else {
            course.prerequisites[0] = '\0';
        }
        
        add_course(list, &course);
    }
    
    fclose(fp);
    return SUCCESS;
}

int save_courses(const CourseList *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return ERROR_FILE_WRITE;
    }
    
    /* Write header */
    fprintf(fp, "course_id,course_code,course_name,credits,capacity,department,prerequisites\n");
    
    /* Write each course */
    for (int i = 0; i < list->count; i++) {
        fprintf(fp, "%d,%s,%s,%d,%d,%s,%s\n",
                list->courses[i].course_id,
                list->courses[i].course_code,
                list->courses[i].course_name,
                list->courses[i].credits,
                list->courses[i].capacity,
                list->courses[i].department,
                list->courses[i].prerequisites);
    }
    
    fclose(fp);
    return SUCCESS;
}

/* ============================================
 * Validation Functions
 * ============================================ */

int validate_course(const Course *course) {
    if (course == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (course->course_id <= 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(course->course_code) == 0 || strlen(course->course_name) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!validate_credits(course->credits)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!validate_capacity(course->capacity)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(course->department) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    return SUCCESS;
}

int course_exists(CourseList *list, int course_id) {
    return find_course_by_id(list, course_id) != NULL ? 1 : 0;
}

int course_code_exists(CourseList *list, const char *course_code) {
    return find_course_by_code(list, course_code) != NULL ? 1 : 0;
}

/* ============================================
 * Input Functions (Interactive)
 * ============================================ */

int input_course_data(Course *course, int is_new) {
    if (course == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (is_new) {
        course->course_id = get_int_input("Enter Course ID: ", 1, 99999);
        if (course->course_id < 0) {
            return ERROR_INVALID_INPUT;
        }
        
        if (!get_string_input("Enter Course Code (e.g., CS101): ", 
                              course->course_code, MAX_COURSE_CODE_LENGTH)) {
            return ERROR_INVALID_INPUT;
        }
    }
    
    if (!get_string_input("Enter Course Name: ", course->course_name, MAX_COURSE_NAME_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    course->credits = get_int_input("Enter Credits (1-6): ", 1, 6);
    if (course->credits < 0) {
        return ERROR_INVALID_INPUT;
    }
    
    course->capacity = get_int_input("Enter Capacity (1-500): ", 1, 500);
    if (course->capacity < 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Department: ", course->department, MAX_DEPARTMENT_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Prerequisites (comma-separated, or press Enter for none): ",
                          course->prerequisites, MAX_PREREQUISITES_LENGTH)) {
        course->prerequisites[0] = '\0';
    }
    
    return SUCCESS;
}

/* ============================================
 * Utility Functions
 * ============================================ */

void copy_course(Course *dest, const Course *src) {
    if (dest == NULL || src == NULL) {
        return;
    }
    
    dest->course_id = src->course_id;
    safe_strcpy(dest->course_code, src->course_code, MAX_COURSE_CODE_LENGTH);
    safe_strcpy(dest->course_name, src->course_name, MAX_COURSE_NAME_LENGTH);
    dest->credits = src->credits;
    dest->capacity = src->capacity;
    safe_strcpy(dest->department, src->department, MAX_DEPARTMENT_LENGTH);
    safe_strcpy(dest->prerequisites, src->prerequisites, MAX_PREREQUISITES_LENGTH);
}

int generate_course_id(CourseList *list) {
    if (list == NULL) {
        return -1;
    }
    
    int max_id = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->courses[i].course_id > max_id) {
            max_id = list->courses[i].course_id;
        }
    }
    
    return max_id + 1;
}

int get_course_count(const CourseList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->count;
}
