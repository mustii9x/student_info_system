/*
 * grade.c
 * Grade Management Implementation
 */

#include "grade.h"
#include <math.h>

#define INITIAL_CAPACITY 1000

/* Initialize grade list */
int grade_list_init(GradeList *list) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    list->grades = (Grade *)malloc(INITIAL_CAPACITY * sizeof(Grade));
    if (list->grades == NULL) return ERROR_MEMORY_ALLOCATION;
    
    list->count = 0;
    list->capacity = INITIAL_CAPACITY;
    return SUCCESS;
}

/* Free grade list */
void grade_list_free(GradeList *list) {
    if (list != NULL && list->grades != NULL) {
        free(list->grades);
        list->grades = NULL;
        list->count = 0;
        list->capacity = 0;
    }
}

/* Expand grade list */
int grade_list_expand(GradeList *list) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    int new_capacity = list->capacity * 2;
    Grade *new_arr = (Grade *)realloc(list->grades, new_capacity * sizeof(Grade));
    if (new_arr == NULL) return ERROR_MEMORY_ALLOCATION;
    
    list->grades = new_arr;
    list->capacity = new_capacity;
    return SUCCESS;
}

/* Copy grade */
void copy_grade(Grade *dest, const Grade *src) {
    if (dest == NULL || src == NULL) return;
    
    dest->grade_id = src->grade_id;
    dest->enrollment_id = src->enrollment_id;
    dest->student_id = src->student_id;
    dest->course_id = src->course_id;
    safe_strcpy(dest->letter_grade, src->letter_grade, sizeof(dest->letter_grade));
    dest->numeric_grade = src->numeric_grade;
    safe_strcpy(dest->semester, src->semester, MAX_SEMESTER_LENGTH);
}

/* Generate grade ID */
int generate_grade_id(GradeList *list) {
    if (list == NULL) return 20001;
    
    int max_id = 20000;
    for (int i = 0; i < list->count; i++) {
        if (list->grades[i].grade_id > max_id) {
            max_id = list->grades[i].grade_id;
        }
    }
    return max_id + 1;
}

/* Get grade count */
int get_grade_count(const GradeList *list) {
    return (list == NULL) ? 0 : list->count;
}

/* Find grade by ID */
Grade *find_grade_by_id(GradeList *list, int grade_id) {
    if (list == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->grades[i].grade_id == grade_id) {
            return &list->grades[i];
        }
    }
    return NULL;
}

/* Find grade by enrollment ID */
Grade *find_grade_by_enrollment(GradeList *list, int enrollment_id) {
    if (list == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->grades[i].enrollment_id == enrollment_id) {
            return &list->grades[i];
        }
    }
    return NULL;
}

/* Find specific grade */
Grade *find_grade(GradeList *list, int student_id, int course_id,
                  const char *semester) {
    if (list == NULL || semester == NULL) return NULL;
    
    for (int i = 0; i < list->count; i++) {
        if (list->grades[i].student_id == student_id &&
            list->grades[i].course_id == course_id &&
            strcmp(list->grades[i].semester, semester) == 0) {
            return &list->grades[i];
        }
    }
    return NULL;
}

/* Check if grade exists */
int grade_exists(GradeList *list, int student_id, int course_id,
                 const char *semester) {
    return find_grade(list, student_id, course_id, semester) != NULL;
}

/* Find grades by student */
int find_grades_by_student(GradeList *list, int student_id,
                           Grade **results, int max_results) {
    if (list == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->grades[i].student_id == student_id) {
            results[count++] = &list->grades[i];
        }
    }
    return count;
}

/* Find grades by course */
int find_grades_by_course(GradeList *list, int course_id,
                          Grade **results, int max_results) {
    if (list == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (list->grades[i].course_id == course_id) {
            results[count++] = &list->grades[i];
        }
    }
    return count;
}

/* Find grades by semester */
int find_grades_by_semester(GradeList *list, const char *semester,
                            Grade **results, int max_results) {
    if (list == NULL || semester == NULL || results == NULL) return 0;
    
    int count = 0;
    for (int i = 0; i < list->count && count < max_results; i++) {
        if (strcmp(list->grades[i].semester, semester) == 0) {
            results[count++] = &list->grades[i];
        }
    }
    return count;
}

/* Validate grade */
int validate_grade_record(const Grade *grade) {
    if (grade == NULL) return ERROR_INVALID_INPUT;
    if (grade->student_id <= 0) return ERROR_INVALID_INPUT;
    if (grade->course_id <= 0) return ERROR_INVALID_INPUT;
    if (!validate_letter_grade(grade->letter_grade)) return ERROR_INVALID_FORMAT;
    if (!validate_numeric_grade(grade->numeric_grade)) return ERROR_INVALID_INPUT;
    return SUCCESS;
}

/* Record a grade */
int record_grade(GradeList *grades, EnrollmentList *enrollments,
                 int student_id, int course_id, const char *semester,
                 const char *letter_grade, double numeric_grade) {
    
    if (grades == NULL || enrollments == NULL || semester == NULL ||
        letter_grade == NULL) {
        return ERROR_INVALID_INPUT;
    }
    
    /* Validate grade */
    if (!validate_letter_grade(letter_grade)) return ERROR_INVALID_FORMAT;
    if (!validate_numeric_grade(numeric_grade)) return ERROR_INVALID_INPUT;
    
    /* Find enrollment */
    Enrollment *e = find_enrollment(enrollments, student_id, course_id, semester);
    if (e == NULL) return ERROR_NOT_ENROLLED;
    
    /* Check if grade already exists */
    if (grade_exists(grades, student_id, course_id, semester)) {
        return ERROR_DUPLICATE_ENTRY;
    }
    
    /* Expand if needed */
    if (grades->count >= grades->capacity) {
        if (grade_list_expand(grades) != SUCCESS) {
            return ERROR_MEMORY_ALLOCATION;
        }
    }
    
    /* Create grade */
    Grade *g = &grades->grades[grades->count];
    g->grade_id = generate_grade_id(grades);
    g->enrollment_id = e->enrollment_id;
    g->student_id = student_id;
    g->course_id = course_id;
    safe_strcpy(g->letter_grade, letter_grade, sizeof(g->letter_grade));
    g->numeric_grade = numeric_grade;
    safe_strcpy(g->semester, semester, MAX_SEMESTER_LENGTH);
    
    /* Update enrollment status to completed */
    safe_strcpy(e->status, STATUS_COMPLETED, sizeof(e->status));
    
    grades->count++;
    return SUCCESS;
}

/* Update grade */
int update_grade(GradeList *list, int grade_id, const char *letter_grade,
                 double numeric_grade) {
    Grade *g = find_grade_by_id(list, grade_id);
    if (g == NULL) return ERROR_NOT_FOUND;
    
    if (!validate_letter_grade(letter_grade)) return ERROR_INVALID_FORMAT;
    if (!validate_numeric_grade(numeric_grade)) return ERROR_INVALID_INPUT;
    
    safe_strcpy(g->letter_grade, letter_grade, sizeof(g->letter_grade));
    g->numeric_grade = numeric_grade;
    return SUCCESS;
}

/* Delete grade */
int delete_grade(GradeList *list, int grade_id) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    int index = -1;
    for (int i = 0; i < list->count; i++) {
        if (list->grades[i].grade_id == grade_id) {
            index = i;
            break;
        }
    }
    
    if (index == -1) return ERROR_NOT_FOUND;
    
    for (int i = index; i < list->count - 1; i++) {
        copy_grade(&list->grades[i], &list->grades[i + 1]);
    }
    list->count--;
    return SUCCESS;
}

/* Calculate student GPA */
double calculate_student_gpa(GradeList *grades, CourseList *courses,
                             int student_id) {
    if (grades == NULL || courses == NULL) return 0.0;
    
    double total_points = 0.0;
    int total_credits = 0;
    
    for (int i = 0; i < grades->count; i++) {
        if (grades->grades[i].student_id == student_id) {
            Course *c = find_course_by_id(courses, grades->grades[i].course_id);
            if (c != NULL) {
                double gpa_points = letter_to_gpa(grades->grades[i].letter_grade);
                if (gpa_points >= 0) {
                    total_points += gpa_points * c->credits;
                    total_credits += c->credits;
                }
            }
        }
    }
    
    if (total_credits == 0) return 0.0;
    return total_points / total_credits;
}

/* Calculate semester GPA */
double calculate_semester_gpa(GradeList *grades, CourseList *courses,
                              int student_id, const char *semester) {
    if (grades == NULL || courses == NULL || semester == NULL) return 0.0;
    
    double total_points = 0.0;
    int total_credits = 0;
    
    for (int i = 0; i < grades->count; i++) {
        if (grades->grades[i].student_id == student_id &&
            strcmp(grades->grades[i].semester, semester) == 0) {
            Course *c = find_course_by_id(courses, grades->grades[i].course_id);
            if (c != NULL) {
                double gpa_points = letter_to_gpa(grades->grades[i].letter_grade);
                if (gpa_points >= 0) {
                    total_points += gpa_points * c->credits;
                    total_credits += c->credits;
                }
            }
        }
    }
    
    if (total_credits == 0) return 0.0;
    return total_points / total_credits;
}

/* Recalculate and update student GPA */
int recalculate_student_gpa(GradeList *grades, CourseList *courses,
                            StudentList *students, int student_id) {
    double new_gpa = calculate_student_gpa(grades, courses, student_id);
    return update_student_gpa(students, student_id, new_gpa);
}

/* Get total credits earned */
int get_total_credits(GradeList *grades, CourseList *courses, int student_id) {
    if (grades == NULL || courses == NULL) return 0;
    
    int total = 0;
    for (int i = 0; i < grades->count; i++) {
        if (grades->grades[i].student_id == student_id) {
            Course *c = find_course_by_id(courses, grades->grades[i].course_id);
            if (c != NULL) {
                total += c->credits;
            }
        }
    }
    return total;
}

/* Calculate course statistics */
int calculate_course_stats(GradeList *grades, int course_id,
                           const char *semester, CourseStats *stats) {
    if (grades == NULL || stats == NULL) return ERROR_INVALID_INPUT;
    
    stats->course_id = course_id;
    if (semester != NULL) {
        safe_strcpy(stats->semester, semester, MAX_SEMESTER_LENGTH);
    } else {
        strcpy(stats->semester, "All");
    }
    
    /* Initialize */
    stats->count = 0;
    stats->average = 0.0;
    stats->min = 100.0;
    stats->max = 0.0;
    stats->std_dev = 0.0;
    for (int i = 0; i < 12; i++) {
        stats->grade_distribution[i] = 0;
    }
    
    double sum = 0.0;
    double grades_arr[1000];
    
    for (int i = 0; i < grades->count; i++) {
        if (grades->grades[i].course_id == course_id) {
            if (semester == NULL || strcmp(grades->grades[i].semester, semester) == 0) {
                double ng = grades->grades[i].numeric_grade;
                grades_arr[stats->count] = ng;
                sum += ng;
                if (ng < stats->min) stats->min = ng;
                if (ng > stats->max) stats->max = ng;
                stats->count++;
            }
        }
    }
    
    if (stats->count == 0) {
        stats->min = 0.0;
        return ERROR_NOT_FOUND;
    }
    
    stats->average = sum / stats->count;
    
    /* Calculate standard deviation */
    double variance = 0.0;
    for (int i = 0; i < stats->count; i++) {
        variance += (grades_arr[i] - stats->average) * (grades_arr[i] - stats->average);
    }
    stats->std_dev = sqrt(variance / stats->count);
    
    return SUCCESS;
}

/* Get grade distribution */
int get_grade_distribution(GradeList *grades, int course_id,
                           const char *semester, int *distribution) {
    if (grades == NULL || distribution == NULL) return 0;
    
    for (int i = 0; i < 12; i++) distribution[i] = 0;
    
    int total = 0;
    for (int i = 0; i < grades->count; i++) {
        if (grades->grades[i].course_id == course_id) {
            if (semester == NULL || strcmp(grades->grades[i].semester, semester) == 0) {
                const char *lg = grades->grades[i].letter_grade;
                if (strcmp(lg, "A") == 0) distribution[0]++;
                else if (strcmp(lg, "A-") == 0) distribution[1]++;
                else if (strcmp(lg, "B+") == 0) distribution[2]++;
                else if (strcmp(lg, "B") == 0) distribution[3]++;
                else if (strcmp(lg, "B-") == 0) distribution[4]++;
                else if (strcmp(lg, "C+") == 0) distribution[5]++;
                else if (strcmp(lg, "C") == 0) distribution[6]++;
                else if (strcmp(lg, "C-") == 0) distribution[7]++;
                else if (strcmp(lg, "D+") == 0) distribution[8]++;
                else if (strcmp(lg, "D") == 0) distribution[9]++;
                else if (strcmp(lg, "D-") == 0) distribution[10]++;
                else if (strcmp(lg, "F") == 0) distribution[11]++;
                total++;
            }
        }
    }
    return total;
}

/* Display grade */
void display_grade(const Grade *g) {
    if (g == NULL) return;
    
    printf("Grade ID:     %d\n", g->grade_id);
    printf("Student ID:   %d\n", g->student_id);
    printf("Course ID:    %d\n", g->course_id);
    printf("Semester:     %s\n", g->semester);
    printf("Letter Grade: %s\n", g->letter_grade);
    printf("Numeric:      %.1f\n", g->numeric_grade);
}

/* Display all grades */
void display_all_grades(const GradeList *list) {
    if (list == NULL || list->count == 0) {
        printf("No grades to display.\n");
        return;
    }
    
    print_line(70, '=');
    printf("%-8s %-10s %-8s %-12s %-6s %s\n",
           "GradeID", "Student", "Course", "Semester", "Grade", "Numeric");
    print_line(70, '-');
    
    for (int i = 0; i < list->count; i++) {
        printf("%-8d %-10d %-8d %-12s %-6s %.1f\n",
               list->grades[i].grade_id,
               list->grades[i].student_id,
               list->grades[i].course_id,
               list->grades[i].semester,
               list->grades[i].letter_grade,
               list->grades[i].numeric_grade);
    }
    print_line(70, '=');
    printf("Total: %d grades\n", list->count);
}

/* Display transcript */
void display_transcript(GradeList *grades, StudentList *students,
                        CourseList *courses, int student_id) {
    Student *s = find_student_by_id(students, student_id);
    if (s == NULL) {
        printf("Student not found.\n");
        return;
    }
    
    printf("\n");
    print_line(70, '=');
    printf("OFFICIAL TRANSCRIPT\n");
    print_line(70, '=');
    printf("Student: %s %s\n", s->first_name, s->last_name);
    printf("ID: %d\n", s->student_id);
    printf("Major: %s\n", s->major);
    print_line(70, '-');
    
    int total_credits = 0;
    int found = 0;
    
    for (int i = 0; i < grades->count; i++) {
        if (grades->grades[i].student_id == student_id) {
            Course *c = find_course_by_id(courses, grades->grades[i].course_id);
            if (c != NULL) {
                printf("%-12s %-8s %-30s %d cr  %s (%.1f)\n",
                       grades->grades[i].semester,
                       c->course_code,
                       c->course_name,
                       c->credits,
                       grades->grades[i].letter_grade,
                       grades->grades[i].numeric_grade);
                total_credits += c->credits;
                found++;
            }
        }
    }
    
    if (found == 0) {
        printf("No grades on record.\n");
    }
    
    print_line(70, '-');
    printf("Total Credits: %d\n", total_credits);
    printf("Cumulative GPA: %.2f\n", calculate_student_gpa(grades, courses, student_id));
    print_line(70, '=');
}

/* Display course stats */
void display_course_stats(const CourseStats *stats) {
    if (stats == NULL) return;
    
    printf("\nCourse Statistics (Course ID: %d, Semester: %s)\n", 
           stats->course_id, stats->semester);
    print_line(40, '-');
    printf("Number of students: %d\n", stats->count);
    printf("Average: %.2f\n", stats->average);
    printf("Minimum: %.2f\n", stats->min);
    printf("Maximum: %.2f\n", stats->max);
    printf("Std Dev: %.2f\n", stats->std_dev);
}

/* Display grade distribution */
void display_grade_distribution(const int *distribution) {
    if (distribution == NULL) return;
    
    const char *grades[] = {"A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D+", "D", "D-", "F"};
    
    printf("\nGrade Distribution:\n");
    print_line(30, '-');
    
    for (int i = 0; i < 12; i++) {
        printf("%-3s: ", grades[i]);
        for (int j = 0; j < distribution[i]; j++) {
            printf("*");
        }
        printf(" (%d)\n", distribution[i]);
    }
}

/* Load grades from file */
int load_grades(GradeList *list, const char *filename) {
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
            if (grade_list_expand(list) != SUCCESS) {
                fclose(fp);
                return ERROR_MEMORY_ALLOCATION;
            }
        }
        
        Grade *g = &list->grades[list->count];
        g->grade_id = atoi(fields[0]);
        g->enrollment_id = atoi(fields[1]);
        g->student_id = atoi(fields[2]);
        g->course_id = atoi(fields[3]);
        safe_strcpy(g->letter_grade, fields[4], sizeof(g->letter_grade));
        g->numeric_grade = atof(fields[5]);
        safe_strcpy(g->semester, fields[6], MAX_SEMESTER_LENGTH);
        
        list->count++;
    }
    
    fclose(fp);
    return SUCCESS;
}

/* Save grades to file */
int save_grades(const GradeList *list, const char *filename) {
    if (list == NULL || filename == NULL) return ERROR_INVALID_INPUT;
    
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) return ERROR_FILE_WRITE;
    
    fprintf(fp, "grade_id,enrollment_id,student_id,course_id,letter_grade,numeric_grade,semester\n");
    
    for (int i = 0; i < list->count; i++) {
        fprintf(fp, "%d,%d,%d,%d,%s,%.1f,%s\n",
                list->grades[i].grade_id,
                list->grades[i].enrollment_id,
                list->grades[i].student_id,
                list->grades[i].course_id,
                list->grades[i].letter_grade,
                list->grades[i].numeric_grade,
                list->grades[i].semester);
    }
    
    fclose(fp);
    return SUCCESS;
}
