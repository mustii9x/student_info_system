/*
 * professor.c
 * Professor Management Implementation for Student Information System
 * 
 */

#include "professor.h"

/* Initial capacity for professor list */
#define INITIAL_CAPACITY 50

/* ============================================
 * Professor List Management Functions
 * ============================================ */

int professor_list_init(ProfessorList *list) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    list->professors = (Professor *)malloc(INITIAL_CAPACITY * sizeof(Professor));
    if (list->professors == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
    return SUCCESS;
}

void professor_list_free(ProfessorList *list) {
    if (list != NULL && list->professors != NULL) {
        free(list->professors);
        list->professors = NULL;
        list->count = 0;
        list->capacity = 0;
    }
}

int professor_list_expand(ProfessorList *list) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    int new_capacity = list->capacity * 2;
    Professor *new_professors = (Professor *)realloc(list->professors,
                                                     new_capacity * sizeof(Professor));
    if (new_professors == NULL) {
        return ERROR_MEMORY_ALLOCATION;
    }
    
    list->professors = new_professors;
    list->capacity = new_capacity;
    return SUCCESS;
}

/* ============================================
 * CRUD Operations
 * ============================================ */

int add_professor(ProfessorList *list, const Professor *professor) {
    if (list == NULL || professor == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    /* Check for duplicate ID */
    if (professor_exists(list, professor->professor_id)) {
        return ERROR_DUPLICATE_ENTRY;
    }
    
    /* Expand if necessary */
    if (list->count >= list->capacity) {
        int result = professor_list_expand(list);
        if (result != SUCCESS) {
            return result;
        }
    }
    
    /* Copy professor to list */
    copy_professor(&list->professors[list->count], professor);
    list->count++;
    
    return SUCCESS;
}

int edit_professor(ProfessorList *list, int professor_id, const Professor *updated) {
    if (list == NULL || updated == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    Professor *professor = find_professor_by_id(list, professor_id);
    if (professor == NULL) {
        return ERROR_NOT_FOUND;
    }
    
    /* Update fields (keep original ID) */
    int original_id = professor->professor_id;
    copy_professor(professor, updated);
    professor->professor_id = original_id;
    
    return SUCCESS;
}

int delete_professor(ProfessorList *list, int professor_id) {
    if (list == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (list->professors[i].professor_id == professor_id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) {
        return ERROR_NOT_FOUND;
    }
    
    /* Shift remaining professors */
    for (int i = index; i < list->count - 1; i++) {
        copy_professor(&list->professors[i], &list->professors[i + 1]);
    }
    
    list->count--;
    return SUCCESS;
}

/* ============================================
 * Search Functions
 * ============================================ */

Professor *find_professor_by_id(ProfessorList *list, int professor_id) {
    if (list == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (list->professors[i].professor_id == professor_id) {
            return &list->professors[i];
        }
    }
    
    return NULL;
}

int find_professors_by_name(ProfessorList *list, const char *name,
                            Professor **results, int max_results) {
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
        
        safe_strcpy(first_lower, list->professors[i].first_name, MAX_NAME_LENGTH);
        safe_strcpy(last_lower, list->professors[i].last_name, MAX_NAME_LENGTH);
        to_lowercase(first_lower);
        to_lowercase(last_lower);
        
        if (strstr(first_lower, search_lower) != NULL ||
            strstr(last_lower, search_lower) != NULL) {
            results[count++] = &list->professors[i];
        }
    }
    
    return count;
}

Professor *find_professor_by_email(ProfessorList *list, const char *email) {
    if (list == NULL || email == NULL) {
        return NULL;
    }
    
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->professors[i].email, email) == 0) {
            return &list->professors[i];
        }
    }
    
    return NULL;
}

int find_professors_by_department(ProfessorList *list, const char *department,
                                  Professor **results, int max_results) {
    if (list == NULL || department == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    char search_lower[MAX_DEPARTMENT_LENGTH];
    safe_strcpy(search_lower, department, MAX_DEPARTMENT_LENGTH);
    to_lowercase(search_lower);
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        char dept_lower[MAX_DEPARTMENT_LENGTH];
        safe_strcpy(dept_lower, list->professors[i].department, MAX_DEPARTMENT_LENGTH);
        to_lowercase(dept_lower);
        
        if (strstr(dept_lower, search_lower) != NULL) {
            results[count++] = &list->professors[i];
        }
    }
    
    return count;
}

int find_professors_by_title(ProfessorList *list, const char *title,
                             Professor **results, int max_results) {
    if (list == NULL || title == NULL || results == NULL || max_results <= 0) {
        return 0;
    }
    
    int count = 0;
    char search_lower[MAX_TITLE_LENGTH];
    safe_strcpy(search_lower, title, MAX_TITLE_LENGTH);
    to_lowercase(search_lower);
    
    for (int i = 0; i < list->count && count < max_results; i++) {
        char title_lower[MAX_TITLE_LENGTH];
        safe_strcpy(title_lower, list->professors[i].title, MAX_TITLE_LENGTH);
        to_lowercase(title_lower);
        
        if (strstr(title_lower, search_lower) != NULL) {
            results[count++] = &list->professors[i];
        }
    }
    
    return count;
}

/* ============================================
 * Display Functions
 * ============================================ */

void display_professor(const Professor *professor) {
    if (professor == NULL) {
        printf("No professor data to display.\n");
        return;
    }
    
    print_line(50, '=');
    printf("PROFESSOR DETAILS\n");
    print_line(50, '=');
    printf("Professor ID:  %d\n", professor->professor_id);
    printf("Name:          %s %s\n", professor->first_name, professor->last_name);
    printf("Email:         %s\n", professor->email);
    printf("Phone:         %s\n", professor->phone);
    printf("Department:    %s\n", professor->department);
    printf("Title:         %s\n", professor->title);
    printf("Office:        %s\n", professor->office);
    print_line(50, '=');
}

void display_all_professors(const ProfessorList *list) {
    if (list == NULL || list->count == 0) {
        printf("No professors to display.\n");
        return;
    }
    
    print_line(105, '=');
    printf("%-6s %-12s %-12s %-30s %-20s %-15s %s\n",
           "ID", "First", "Last", "Email", "Department", "Title", "Office");
    print_line(105, '-');
    
    for (int i = 0; i < list->count; i++) {
        printf("%-6d %-12.12s %-12.12s %-30.30s %-20.20s %-15.15s %s\n",
               list->professors[i].professor_id,
               list->professors[i].first_name,
               list->professors[i].last_name,
               list->professors[i].email,
               list->professors[i].department,
               list->professors[i].title,
               list->professors[i].office);
    }
    
    print_line(105, '=');
    printf("Total: %d professors\n", list->count);
}

void display_professor_brief(const Professor *professor) {
    if (professor == NULL) {
        return;
    }
    printf("%d - %s %s %s (%s)\n",
           professor->professor_id, professor->title,
           professor->first_name, professor->last_name,
           professor->department);
}

/* ============================================
 * File I/O Functions
 * ============================================ */

int load_professors(ProfessorList *list, const char *filename) {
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
        if (num_fields < 8) {
            continue;
        }
        
        Professor professor;
        professor.professor_id = atoi(fields[0]);
        safe_strcpy(professor.first_name, fields[1], MAX_NAME_LENGTH);
        safe_strcpy(professor.last_name, fields[2], MAX_NAME_LENGTH);
        safe_strcpy(professor.email, fields[3], MAX_EMAIL_LENGTH);
        safe_strcpy(professor.phone, fields[4], MAX_PHONE_LENGTH);
        safe_strcpy(professor.department, fields[5], MAX_DEPARTMENT_LENGTH);
        safe_strcpy(professor.title, fields[6], MAX_TITLE_LENGTH);
        safe_strcpy(professor.office, fields[7], MAX_OFFICE_LENGTH);
        
        add_professor(list, &professor);
    }
    
    fclose(fp);
    return SUCCESS;
}

int save_professors(const ProfessorList *list, const char *filename) {
    if (list == NULL || filename == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return ERROR_FILE_WRITE;
    }
    
    /* Write header */
    fprintf(fp, "professor_id,first_name,last_name,email,phone,department,title,office\n");
    
    /* Write each professor */
    for (int i = 0; i < list->count; i++) {
        fprintf(fp, "%d,%s,%s,%s,%s,%s,%s,%s\n",
                list->professors[i].professor_id,
                list->professors[i].first_name,
                list->professors[i].last_name,
                list->professors[i].email,
                list->professors[i].phone,
                list->professors[i].department,
                list->professors[i].title,
                list->professors[i].office);
    }
    
    fclose(fp);
    return SUCCESS;
}

/* ============================================
 * Validation Functions
 * ============================================ */

int validate_professor(const Professor *professor) {
    if (professor == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (professor->professor_id <= 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (strlen(professor->first_name) == 0 || strlen(professor->last_name) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!validate_email(professor->email)) {
        return ERROR_INVALID_FORMAT;
    }
    
    if (!validate_phone(professor->phone)) {
        return ERROR_INVALID_FORMAT;
    }
    
    if (strlen(professor->department) == 0) {
        return ERROR_INVALID_INPUT;
    }
    
    return SUCCESS;
}

int professor_exists(ProfessorList *list, int professor_id) {
    return find_professor_by_id(list, professor_id) != NULL ? 1 : 0;
}

/* ============================================
 * Input Functions (Interactive)
 * ============================================ */

int input_professor_data(Professor *professor, int is_new) {
    if (professor == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    if (is_new) {
        professor->professor_id = get_int_input("Enter Professor ID: ", 1, 99999);
        if (professor->professor_id < 0) {
            return ERROR_INVALID_INPUT;
        }
    }
    
    if (!get_string_input("Enter First Name: ", professor->first_name, MAX_NAME_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Last Name: ", professor->last_name, MAX_NAME_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    while (1) {
        if (!get_string_input("Enter Email: ", professor->email, MAX_EMAIL_LENGTH)) {
            return ERROR_INVALID_INPUT;
        }
        if (validate_email(professor->email)) {
            break;
        }
        printf("Error: Invalid email format.\n");
    }
    
    while (1) {
        if (!get_string_input("Enter Phone (XXX-XXXX): ", professor->phone, MAX_PHONE_LENGTH)) {
            return ERROR_INVALID_INPUT;
        }
        if (validate_phone(professor->phone)) {
            break;
        }
        printf("Error: Invalid phone format.\n");
    }
    
    if (!get_string_input("Enter Department: ", professor->department, MAX_DEPARTMENT_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Title (e.g., Professor, Associate Professor): ",
                          professor->title, MAX_TITLE_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    if (!get_string_input("Enter Office (e.g., ENG-301): ", professor->office, MAX_OFFICE_LENGTH)) {
        return ERROR_INVALID_INPUT;
    }
    
    return SUCCESS;
}

/* ============================================
 * Utility Functions
 * ============================================ */

void copy_professor(Professor *dest, const Professor *src) {
    if (dest == NULL || src == NULL) {
        return;
    }
    
    dest->professor_id = src->professor_id;
    safe_strcpy(dest->first_name, src->first_name, MAX_NAME_LENGTH);
    safe_strcpy(dest->last_name, src->last_name, MAX_NAME_LENGTH);
    safe_strcpy(dest->email, src->email, MAX_EMAIL_LENGTH);
    safe_strcpy(dest->phone, src->phone, MAX_PHONE_LENGTH);
    safe_strcpy(dest->department, src->department, MAX_DEPARTMENT_LENGTH);
    safe_strcpy(dest->title, src->title, MAX_TITLE_LENGTH);
    safe_strcpy(dest->office, src->office, MAX_OFFICE_LENGTH);
}

int generate_professor_id(ProfessorList *list) {
    if (list == NULL) {
        return -1;
    }
    
    int max_id = 5000;  /* Start professor IDs at 5001 */
    for (int i = 0; i < list->count; i++) {
        if (list->professors[i].professor_id > max_id) {
            max_id = list->professors[i].professor_id;
        }
    }
    
    return max_id + 1;
}

int get_professor_count(const ProfessorList *list) {
    if (list == NULL) {
        return 0;
    }
    return list->count;
}
