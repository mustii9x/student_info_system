/*
 * enrollment.c
 * Enrollment Management Implementation
 */

#include "enrollment.h"

#define INITIAL_CAPACITY 500

/* Initialize enrollment list */
int enrollment_list_init(EnrollmentList *list) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    list->enrollments = (Enrollment *)malloc(INITIAL_CAPACITY * sizeof(Enrollment));
    if (list->enrollments == NULL) return ERROR_MEMORY_ALLOCATION;
    
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
    return SUCCESS;
}

/* Free enrollment list */
void enrollment_list_free(EnrollmentList *list) {
    if (list != NULL && list->enrollments != NULL) {
        free(list->enrollments);
        list->enrollments = NULL;
        list->count = 0;
        list->capacity = 0;
    }
}

/* Expand enrollment list */
int enrollment_list_expand(EnrollmentList *list) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    int new_capacity = list->capacity * 2;
    Enrollment *new_arr = (Enrollment *)realloc(list->enrollments, 
                                                 new_capacity * sizeof(Enrollment));
    if (new_arr == NULL) return ERROR_MEMORY_ALLOCATION;
    
    list->enrollments = new_arr;
    list->capacity = new_capacity;
    return SUCCESS;
}

/* Copy enrollment */
void copy_enrollment(Enrollment *dest, const Enrollment *src) {
    if (dest == NULL || src == NULL) return;
    
    dest->enrollment_id = src->enrollment_id;
    dest->student_id = src->student_id;
    dest->course_id = src->course_id;
    dest->professor_id = src->professor_id;
    safe_strcpy(dest->semester, src->semester, MAX_SEMESTER_LENGTH);
    safe_strcpy(dest->enrollment_date, src->enrollment_date, MAX_DATE_LENGTH);
    safe_strcpy(dest->status, src->status, sizeof(dest->status));
}

/* Generate new enrollment ID */
int generate_enrollment_id(EnrollmentList *list) {
    if (list == NULL) return 10001;
    
    int max_id = 10000;
    for (int i = 0; i < list->count; i++) {
        if (list->enrollments[i].enrollment_id > max_id) {
            max_id = list->enrollments[i].enrollment_id;
        }
    }
    return max_id + 1;
}

/* Get enrollment count */
int get_enrollment_count(const EnrollmentList *list) {
    return (list == NULL) ? 0 : list->count;
}

/* Find enrollment by ID */
Enrollment *find_enrollment_by_id(EnrollmentList *list, int enrollment_id) {
    if (list == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->enrollments[i].enrollment_id == enrollment_id) {
            return &list->enrollments[i];
        }
    }
    return NULL;
}

/* Find enrollment by student, course, semester */
Enrollment *find_enrollment(EnrollmentList *list, int student_id,
                            int course_id, const char *semester) {
    if (list == NULL || semester == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->enrollments[i].student_id == student_id &&
            list->enrollments[i].course_id == course_id &&
            strcmp(list->enrollments[i].semester, semester) == 0) {
            return &list->enrollments[i];
        }
    }
    return NULL;
}

/* Check if enrollment exists */
int enrollment_exists(EnrollmentList *list, int student_id, int course_id,
                      const char *semester) {
    return find_enrollment(list, student_id, course_id, semester) != NULL;
}

/* Check if student completed a course */
int has_completed_course(EnrollmentList *list, int student_id, int course_id) {
    if (list == NULL) return 0;
    
    for (int i = 0; i < list->count; i++) {
        if (list->enrollments[i].student_id == student_id &&
            list->enrollments[i].course_id == course_id &&
            strcmp(list->enrollments[i].status, STATUS_COMPLETED) == 0) {
            return 1;
        }
    }
    return 0;
}

/* Get completed courses for a student */
int get_completed_courses(EnrollmentList *list, int student_id,
                          int *course_ids, int max_courses) {
    if (list == NULL || course_ids == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_courses; i++) {
        if (list->enrollments[i].student_id == student_id &&
            strcmp(list->enrollments[i].status, STATUS_COMPLETED) == 0) {
            course_ids[count++] = list->enrollments[i].course_id;
        }
    }
    return count;
}

/* Check prerequisites */
int check_prerequisites(EnrollmentList *enrollments, CourseList *courses,
                        int student_id, int course_id) {
    if (enrollments == NULL || courses == NULL) return 0;
    
    Course *course = find_course_by_id(courses, course_id);
    if (course == NULL) return 0;
    
    /* No prerequisites means OK */
    if (strlen(course->prerequisites) == 0) return 1;
    
    /* Get prerequisites */
    char prereqs[MAX_PREREQUISITES][MAX_COURSE_CODE_LENGTH];
    int num_prereqs = get_prerequisites(course, prereqs, MAX_PREREQUISITES);
    
    /* Check each prerequisite */
    for (int i = 0; i < num_prereqs; i++) {
        Course *prereq = find_course_by_code(courses, prereqs[i]);
        if (prereq == NULL) continue;
        
        if (!has_completed_course(enrollments, student_id, prereq->course_id)) {
            return 0;
        }
    }
    return 1;
}

/* Get missing prerequisites */
int get_missing_prerequisites(EnrollmentList *enrollments, CourseList *courses,
                              int student_id, int course_id,
                              char missing[][MAX_COURSE_CODE_LENGTH], int max_missing) {
    if (enrollments == NULL || courses == NULL || missing == NULL) return 0;
    
    Course *course = find_course_by_id(courses, course_id);
    if (course == NULL || strlen(course->prerequisites) == 0) return 0;
    
    char prereqs[MAX_PREREQUISITES][MAX_COURSE_CODE_LENGTH];
    int num_prereqs = get_prerequisites(course, prereqs, MAX_PREREQUISITES);
    
    int count = 0;
    for (int i = 0; i < num_prereqs && count < max_missing; i++) {
        Course *prereq = find_course_by_code(courses, prereqs[i]);
        if (prereq == NULL) continue;
        
        if (!has_completed_course(enrollments, student_id, prereq->course_id)) {
            safe_strcpy(missing[count++], prereqs[i], MAX_COURSE_CODE_LENGTH);
        }
    }
    return count;
}

/* Get course enrollment count for a semester */
int get_course_enrollment_count(EnrollmentList *list, int course_id,
                                const char *semester) {
    if (list == NULL || semester == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count; i++) {
        if (list->enrollments[i].course_id == course_id &&
            strcmp(list->enrollments[i].semester, semester) == 0 &&
            strcmp(list->enrollments[i].status, STATUS_ENROLLED) == 0) {
            count++;
        }
    }
    return count;
}

/* Check if course has capacity */
int has_capacity(EnrollmentList *enrollments, CourseList *courses,
                 int course_id, const char *semester) {
    if (enrollments == NULL || courses == NULL) return 0;
    
    Course *course = find_course_by_id(courses, course_id);
    if (course == NULL) return 0;
    
    int enrolled = get_course_enrollment_count(enrollments, course_id, semester);
    return enrolled < course->capacity;
}

/* Enroll a student */
int enroll_student(EnrollmentList *enrollments, StudentList *students,
                   CourseList *courses, ProfessorList *professors,
                   int student_id, int course_id, int professor_id,
                   const char *semester) {
    
    if (enrollments == NULL || students == NULL || courses == NULL ||
        professors == NULL || semester == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    /* Validate student */
    if (!student_exists(students, student_id)) {
        return ERROR_NOT_FOUND;
    }
    
    /* Validate course */
    if (!course_exists(courses, course_id)) {
        return ERROR_NOT_FOUND;
    }
    
    /* Validate professor */
    if (!professor_exists(professors, professor_id)) {
        return ERROR_NOT_FOUND;
    }
    
    /* Check already enrolled */
    if (enrollment_exists(enrollments, student_id, course_id, semester)) {
        return ERROR_ALREADY_ENROLLED;
    }
    
    /* Check prerequisites */
    if (!check_prerequisites(enrollments, courses, student_id, course_id)) {
        return ERROR_PREREQUISITE_NOT_MET;
    }
    
    /* Check capacity */
    if (!has_capacity(enrollments, courses, course_id, semester)) {
        return ERROR_CAPACITY_FULL;
    }
    
    /* Expand if needed */
    if (enrollments->count >= enrollments->capacity) {
        if (enrollment_list_expand(enrollments) != SUCCESS) {
            return ERROR_MEMORY_ALLOCATION;
        }
    }
    
    /* Create enrollment */
    Enrollment *e = &enrollments->enrollments[enrollments->count];
    e->enrollment_id = generate_enrollment_id(enrollments);
    e->student_id = student_id;
    e->course_id = course_id;
    e->professor_id = professor_id;
    safe_strcpy(e->semester, semester, MAX_SEMESTER_LENGTH);
    get_current_date(e->enrollment_date, MAX_DATE_LENGTH);
    safe_strcpy(e->status, STATUS_ENROLLED, sizeof(e->status));
    
    enrollments->count++;
    return SUCCESS;
}

/* Drop student from course */
int drop_student(EnrollmentList *list, int student_id, int course_id,
                 const char *semester) {
    Enrollment *e = find_enrollment(list, student_id, course_id, semester);
    if (e == NULL) return ERROR_NOT_ENROLLED;
    
    safe_strcpy(e->status, STATUS_DROPPED, sizeof(e->status));
    return SUCCESS;
}

/* Update enrollment status */
int update_enrollment_status(EnrollmentList *list, int enrollment_id,
                             const char *new_status) {
    Enrollment *e = find_enrollment_by_id(list, enrollment_id);
    if (e == NULL) return ERROR_NOT_FOUND;
    
    safe_strcpy(e->status, new_status, sizeof(e->status));
    return SUCCESS;
}

/* Delete enrollment */
int delete_enrollment(EnrollmentList *list, int enrollment_id) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (list->enrollments[i].enrollment_id == enrollment_id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return ERROR_NOT_FOUND;
    
    for (int i = index; i < list->count - 1; i++) {
        copy_enrollment(&list->enrollments[i], &list->enrollments[i + 1]);
    }
    list->count--;
    return SUCCESS;
}

/* Find enrollments by student */
int find_enrollments_by_student(EnrollmentList *list, int student_id,
                                Enrollment **results, int max_results) {
    if (list == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->enrollments[i].student_id == student_id) {
            results[count++] = &list->enrollments[i];
        }
    }
    return count;
}

/* Find enrollments by course */
int find_enrollments_by_course(EnrollmentList *list, int course_id,
                               Enrollment **results, int max_results) {
    if (list == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->enrollments[i].course_id == course_id) {
            results[count++] = &list->enrollments[i];
        }
    }
    return count;
}

/* Find enrollments by course and semester */
int find_enrollments_by_course_semester(EnrollmentList *list, int course_id,
                                        const char *semester, Enrollment **results,
                                        int max_results) {
    if (list == NULL || semester == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->enrollments[i].course_id == course_id &&
            strcmp(list->enrollments[i].semester, semester) == 0) {
            results[count++] = &list->enrollments[i];
        }
    }
    return count;
}

/* Find enrollments by professor */
int find_enrollments_by_professor(EnrollmentList *list, int professor_id,
                                  Enrollment **results, int max_results) {
    if (list == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->enrollments[i].professor_id == professor_id) {
            results[count++] = &list->enrollments[i];
        }
    }
    return count;
}

/* Find enrollments by semester */
int find_enrollments_by_semester(EnrollmentList *list, const char *semester,
                                 Enrollment **results, int max_results) {
    if (list == NULL || semester == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (strcmp(list->enrollments[i].semester, semester) == 0) {
            results[count++] = &list->enrollments[i];
        }
    }
    return count;
}

/* Validate enrollment */
int validate_enrollment(const Enrollment *enrollment) {
    if (enrollment == NULL) return ERROR_INVALID_INPUT;
    if (enrollment->student_id <= 0) return ERROR_INVALID_INPUT;
    if (enrollment->course_id <= 0) return ERROR_INVALID_INPUT;
    if (!validate_semester(enrollment->semester)) return ERROR_INVALID_FORMAT;
    return SUCCESS;
}

/* Display enrollment */
void display_enrollment(const Enrollment *e) {
    if (e == NULL) return;
    
    printf("Enrollment ID: %d\n", e->enrollment_id);
    printf("Student ID:    %d\n", e->student_id);
    printf("Course ID:     %d\n", e->course_id);
    printf("Professor ID:  %d\n", e->professor_id);
    printf("Semester:      %s\n", e->semester);
    printf("Date:          %s\n", e->enrollment_date);
    printf("Status:        %s\n", e->status);
}

/* Display all enrollments */
void display_all_enrollments(const EnrollmentList *list) {
    if (list == NULL || list->count == 0) {
        printf("No enrollments to display.\n");
        return;
    }
    
    print_line(80, '=');
    printf("%-8s %-10s %-8s %-8s %-12s %-12s %s\n",
           "EnrID", "Student", "Course", "Prof", "Semester", "Date", "Status");
    print_line(80, '-');
    
    for (int i = 0; i < list->count; i++) {
        printf("%-8d %-10d %-8d %-8d %-12s %-12s %s\n",
               list->enrollments[i].enrollment_id,
               list->enrollments[i].student_id,
               list->enrollments[i].course_id,
               list->enrollments[i].professor_id,
               list->enrollments[i].semester,
               list->enrollments[i].enrollment_date,
               list->enrollments[i].status);
    }
    print_line(80, '=');
    printf("Total: %d enrollments\n", list->count);
}

/* Display student enrollments */
void display_student_enrollments(EnrollmentList *enrollments, StudentList *students,
                                 CourseList *courses, int student_id) {
    Student *s = find_student_by_id(students, student_id);
    if (s == NULL) {
        printf("Student not found.\n");
        return;
    }
    
    printf("\nEnrollments for %s %s (ID: %d)\n", s->first_name, s->last_name, student_id);
    print_line(60, '-');
    
    int found = 0;
    for (int i = 0; i < enrollments->count; i++) {
        if (enrollments->enrollments[i].student_id == student_id) {
            Course *c = find_course_by_id(courses, enrollments->enrollments[i].course_id);
            printf("%s - %s (%s) - %s\n",
                   c ? c->course_code : "Unknown",
                   c ? c->course_name : "Unknown",
                   enrollments->enrollments[i].semester,
                   enrollments->enrollments[i].status);
            found++;
        }
    }
    
    if (found == 0) {
        printf("No enrollments found.\n");
    }
}

/* Display course roster */
void display_course_roster(EnrollmentList *enrollments, StudentList *students,
                           CourseList *courses, int course_id, const char *semester) {
    Course *c = find_course_by_id(courses, course_id);
    if (c == NULL) {
        printf("Course not found.\n");
        return;
    }
    
    printf("\nCourse Roster: %s - %s (%s)\n", c->course_code, c->course_name, semester);
    print_line(60, '-');
    
    int found = 0;
    for (int i = 0; i < enrollments->count; i++) {
        if (enrollments->enrollments[i].course_id == course_id &&
            strcmp(enrollments->enrollments[i].semester, semester) == 0 &&
            strcmp(enrollments->enrollments[i].status, STATUS_ENROLLED) == 0) {
            
            Student *s = find_student_by_id(students, enrollments->enrollments[i].student_id);
            if (s != NULL) {
                printf("%d - %s %s\n", s->student_id, s->first_name, s->last_name);
                found++;
            }
        }
    }
    
    printf("\nTotal enrolled: %d / %d\n", found, c->capacity);
}

/* Load enrollments from file */
int load_enrollments(EnrollmentList *list, const char *filename) {
    if (list == NULL || filename == NULL) return ERROR_INVALID_INPUT;
    
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return ERROR_FILE_NOT_FOUND;
    
    char line[MAX_LINE_LENGTH];
    char *fields[10];
    
    /* Skip header */
    if (fgets(line, sizeof(line), fp) == NULL) {
        fclose(fp);
        return SUCCESS;
    }
    
    while (fgets(line, sizeof(line), fp) != NULL) {
        int num = parse_csv_line(line, fields, 10);
        if (num < 7) continue;
        
        if (list->count >= list->capacity) {
            if (enrollment_list_expand(list) != SUCCESS) {
                fclose(fp);
                return ERROR_MEMORY_ALLOCATION;
            }
        }
        
        Enrollment *e = &list->enrollments[list->count];
        e->enrollment_id = atoi(fields[0]);
        e->student_id = atoi(fields[1]);
        e->course_id = atoi(fields[2]);
        e->professor_id = atoi(fields[3]);
        safe_strcpy(e->semester, fields[4], MAX_SEMESTER_LENGTH);
        safe_strcpy(e->enrollment_date, fields[5], MAX_DATE_LENGTH);
        safe_strcpy(e->status, fields[6], sizeof(e->status));
        
        list->count++;
    }
    
    fclose(fp);
    return SUCCESS;
}

/* Save enrollments to file */
int save_enrollments(const EnrollmentList *list, const char *filename) {
    if (list == NULL || filename == NULL) return ERROR_INVALID_INPUT;
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) return ERROR_FILE_WRITE;
    
    fprintf(fp, "enrollment_id,student_id,course_id,professor_id,semester,enrollment_date,status\n");
    
    for (int i = 0; i < list->count; i++) {
        fprintf(fp, "%d,%d,%d,%d,%s,%s,%s\n",
                list->enrollments[i].enrollment_id,
                list->enrollments[i].student_id,
                list->enrollments[i].course_id,
                list->enrollments[i].professor_id,
                list->enrollments[i].semester,
                list->enrollments[i].enrollment_date,
                list->enrollments[i].status);
    }
    
    fclose(fp);
    return SUCCESS;
}
