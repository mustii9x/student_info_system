/*
 * utils.c
 * Utility Functions Implementation for Student Information System
 * 
 * Author: Mustafa AYDIN
 */

#include "utils.h"

/* ============================================
 * Input Validation Functions
 * ============================================ */

int validate_student_id(int id) {
    if (id < 2000000 || id > 2099999) {
        return 0;
    }
    int year = id / 1000;
    if (year < 2000 || year > 2099) {
        return 0;
    }
    int seq = id % 1000;
    if (seq < 1 || seq > 999) {
        return 0;
    }
    return 1;
}

int validate_email(const char *email) {
    if (email == NULL || strlen(email) == 0) {
        return 0;
    }
    const char *at_sign = strchr(email, '@');
    if (at_sign == NULL || at_sign == email) {
        return 0;
    }
    if (strlen(at_sign + 1) == 0) {
        return 0;
    }
    const char *dot = strchr(at_sign, '.');
    if (dot == NULL || dot == at_sign + 1 || strlen(dot + 1) == 0) {
        return 0;
    }
    for (const char *p = email; *p; p++) {
        if (*p == ' ' || *p == '\t' || *p == '\n') {
            return 0;
        }
    }
    return 1;
}

int validate_phone(const char *phone) {
    if (phone == NULL || strlen(phone) != 8) {
        return 0;
    }
    for (int i = 0; i < 8; i++) {
        if (i == 3) {
            if (phone[i] != '-') return 0;
        } else {
            if (!isdigit(phone[i])) return 0;
        }
    }
    return 1;
}

int validate_gpa(double gpa) {
    return (gpa >= 0.0 && gpa <= 4.0);
}

int validate_year(int year) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    int current_year = tm_info->tm_year + 1900;
    return (year >= 1900 && year <= current_year + 1);
}

int validate_date(const char *date) {
    if (date == NULL || strlen(date) != 10) {
        return 0;
    }
    int year, month, day;
    if (sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) {
        return 0;
    }
    if (date[4] != '-' || date[7] != '-') {
        return 0;
    }
    if (!validate_year(year) || month < 1 || month > 12) {
        return 0;
    }
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
        days_in_month[1] = 29;
    }
    if (day < 1 || day > days_in_month[month - 1]) {
        return 0;
    }
    return 1;
}

int validate_semester(const char *semester) {
    if (semester == NULL || strlen(semester) < 9) {
        return 0;
    }
    int year;
    char season[10];
    if (sscanf(semester, "%d-%9s", &year, season) != 2) {
        return 0;
    }
    if (semester[4] != '-') {
        return 0;
    }
    if (!validate_year(year)) {
        return 0;
    }
    if (strcmp(season, "FALL") != 0 && strcmp(season, "SPRING") != 0) {
        return 0;
    }
    return 1;
}

int validate_numeric_grade(double grade) {
    return (grade >= 0.0 && grade <= 100.0);
}

int validate_letter_grade(const char *grade) {
    if (grade == NULL || strlen(grade) == 0) {
        return 0;
    }
    const char *valid_grades[] = {
        "A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D+", "D", "D-", "F"
    };
    int num_valid = sizeof(valid_grades) / sizeof(valid_grades[0]);
    for (int i = 0; i < num_valid; i++) {
        if (strcmp(grade, valid_grades[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int validate_credits(int credits) {
    return (credits >= 1 && credits <= 6);
}

int validate_capacity(int capacity) {
    return (capacity >= 1 && capacity <= 500);
}

/* ============================================
 * String Manipulation Functions
 * ============================================ */

char *trim_whitespace(char *str) {
    if (str == NULL) return NULL;
    while (isspace((unsigned char)*str)) str++;
    if (*str == 0) return str;
    char *end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    end[1] = '\0';
    return str;
}

void to_lowercase(char *str) {
    if (str == NULL) return;
    for (; *str; str++) {
        *str = tolower((unsigned char)*str);
    }
}

void to_uppercase(char *str) {
    if (str == NULL) return;
    for (; *str; str++) {
        *str = toupper((unsigned char)*str);
    }
}

void safe_strcpy(char *dest, const char *src, size_t size) {
    if (dest == NULL || size == 0) return;
    if (src == NULL) {
        dest[0] = '\0';
        return;
    }
    size_t i;
    for (i = 0; i < size - 1 && src[i] != '\0'; i++) {
        dest[i] = src[i];
    }
    dest[i] = '\0';
}

int is_numeric(const char *str) {
    if (str == NULL || *str == '\0') return 0;
    for (; *str; str++) {
        if (!isdigit((unsigned char)*str)) return 0;
    }
    return 1;
}

int is_alphabetic(const char *str) {
    if (str == NULL || *str == '\0') return 0;
    for (; *str; str++) {
        if (!isalpha((unsigned char)*str) && *str != ' ') return 0;
    }
    return 1;
}

/* ============================================
 * File I/O Helper Functions
 * ============================================ */

int file_exists(const char *filename) {
    if (filename == NULL) return 0;
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        fclose(fp);
        return 1;
    }
    return 0;
}

int create_backup(const char *filename) {
    if (filename == NULL || !file_exists(filename)) {
        return ERROR_FILE_NOT_FOUND;
    }
    char backup_name[MAX_PATH_LENGTH];
    snprintf(backup_name, sizeof(backup_name), "%s.bak", filename);
    
    FILE *src = fopen(filename, "r");
    if (src == NULL) return ERROR_FILE_NOT_FOUND;
    
    FILE *dst = fopen(backup_name, "w");
    if (dst == NULL) {
        fclose(src);
        return ERROR_FILE_WRITE;
    }
    
    char buffer[1024];
    size_t bytes;
    while ((bytes = fread(buffer, 1, sizeof(buffer), src)) > 0) {
        if (fwrite(buffer, 1, bytes, dst) != bytes) {
            fclose(src);
            fclose(dst);
            return ERROR_FILE_WRITE;
        }
    }
    
    fclose(src);
    fclose(dst);
    return SUCCESS;
}

int count_file_lines(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) return -1;
    
    int count = 0;
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        count++;
    }
    fclose(fp);
    return count;
}

int parse_csv_line(char *line, char **fields, int max_fields) {
    if (line == NULL || fields == NULL || max_fields <= 0) {
        return 0;
    }
    
    int field_count = 0;
    char *ptr = line;
    int in_quotes = 0;
    char *field_start = ptr;
    
    /* Remove trailing newline */
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
        line[len - 1] = '\0';
        len--;
    }
    if (len > 0 && line[len - 1] == '\r') {
        line[len - 1] = '\0';
    }
    
    while (*ptr && field_count < max_fields) {
        if (*ptr == '"') {
            in_quotes = !in_quotes;
            ptr++;
        } else if (*ptr == ',' && !in_quotes) {
            *ptr = '\0';
            fields[field_count++] = trim_whitespace(field_start);
            field_start = ptr + 1;
            ptr++;
        } else {
            ptr++;
        }
    }
    
    /* Don't forget the last field */
    if (field_count < max_fields) {
        fields[field_count++] = trim_whitespace(field_start);
    }
    
    return field_count;
}

void escape_csv_field(const char *str, char *buffer, size_t buffer_size) {
    if (str == NULL || buffer == NULL || buffer_size == 0) {
        if (buffer && buffer_size > 0) buffer[0] = '\0';
        return;
    }
    
    int needs_quotes = 0;
    for (const char *p = str; *p; p++) {
        if (*p == ',' || *p == '"' || *p == '\n') {
            needs_quotes = 1;
            break;
        }
    }
    
    if (!needs_quotes) {
        safe_strcpy(buffer, str, buffer_size);
        return;
    }
    
    size_t pos = 0;
    buffer[pos++] = '"';
    
    for (const char *p = str; *p && pos < buffer_size - 2; p++) {
        if (*p == '"') {
            buffer[pos++] = '"';
        }
        if (pos < buffer_size - 2) {
            buffer[pos++] = *p;
        }
    }
    
    buffer[pos++] = '"';
    buffer[pos] = '\0';
}

/* ============================================
 * Input Functions
 * ============================================ */

int get_int_input(const char *prompt, int min, int max) {
    char buffer[64];
    int value;
    
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return -1;
        }
        
        buffer[strcspn(buffer, "\n")] = '\0';
        
        if (strlen(buffer) == 0) {
            printf("Error: Please enter a value.\n");
            continue;
        }
        
        char *endptr;
        value = (int)strtol(buffer, &endptr, 10);
        
        if (*endptr != '\0') {
            printf("Error: Please enter a valid integer.\n");
            continue;
        }
        
        if (value < min || value > max) {
            printf("Error: Value must be between %d and %d.\n", min, max);
            continue;
        }
        
        return value;
    }
}

int get_string_input(const char *prompt, char *buffer, size_t size) {
    printf("%s", prompt);
    
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }
    
    buffer[strcspn(buffer, "\n")] = '\0';
    
    char *trimmed = trim_whitespace(buffer);
    if (trimmed != buffer) {
        memmove(buffer, trimmed, strlen(trimmed) + 1);
    }
    
    return strlen(buffer) > 0 ? 1 : 0;
}

double get_double_input(const char *prompt, double min, double max) {
    char buffer[64];
    double value;
    
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return -1.0;
        }
        
        buffer[strcspn(buffer, "\n")] = '\0';
        
        if (strlen(buffer) == 0) {
            printf("Error: Please enter a value.\n");
            continue;
        }
        
        char *endptr;
        value = strtod(buffer, &endptr);
        
        if (*endptr != '\0') {
            printf("Error: Please enter a valid number.\n");
            continue;
        }
        
        if (value < min || value > max) {
            printf("Error: Value must be between %.2f and %.2f.\n", min, max);
            continue;
        }
        
        return value;
    }
}

void clear_input_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void press_enter_to_continue(void) {
    printf("\nPress Enter to continue...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ============================================
 * Error Handling Functions
 * ============================================ */

const char *get_error_message(int error_code) {
    switch (error_code) {
        case SUCCESS:
            return "Operation completed successfully";
        case ERROR_INVALID_INPUT:
            return "Invalid input provided";
        case ERROR_FILE_NOT_FOUND:
            return "File not found";
        case ERROR_MEMORY_ALLOCATION:
            return "Memory allocation failed";
        case ERROR_DUPLICATE_ENTRY:
            return "Duplicate entry already exists";
        case ERROR_NOT_FOUND:
            return "Record not found";
        case ERROR_CAPACITY_FULL:
            return "Course capacity is full";
        case ERROR_PREREQUISITE_NOT_MET:
            return "Prerequisites not met";
        case ERROR_INVALID_FORMAT:
            return "Invalid format";
        case ERROR_FILE_WRITE:
            return "Error writing to file";
        case ERROR_ALREADY_ENROLLED:
            return "Student is already enrolled in this course";
        case ERROR_NOT_ENROLLED:
            return "Student is not enrolled in this course";
        case ERROR_HAS_DEPENDENCIES:
            return "Cannot delete: record has dependencies";
        default:
            return "Unknown error";
    }
}

void print_error(int error_code, const char *context) {
    fprintf(stderr, "Error: %s", get_error_message(error_code));
    if (context != NULL && strlen(context) > 0) {
        fprintf(stderr, " - %s", context);
    }
    fprintf(stderr, "\n");
}

/* ============================================
 * Grade Conversion Functions
 * ============================================ */

double letter_to_gpa(const char *letter_grade) {
    if (letter_grade == NULL) return -1.0;
    
    if (strcmp(letter_grade, "A") == 0) return 4.0;
    if (strcmp(letter_grade, "A-") == 0) return 3.7;
    if (strcmp(letter_grade, "B+") == 0) return 3.3;
    if (strcmp(letter_grade, "B") == 0) return 3.0;
    if (strcmp(letter_grade, "B-") == 0) return 2.7;
    if (strcmp(letter_grade, "C+") == 0) return 2.3;
    if (strcmp(letter_grade, "C") == 0) return 2.0;
    if (strcmp(letter_grade, "C-") == 0) return 1.7;
    if (strcmp(letter_grade, "D+") == 0) return 1.3;
    if (strcmp(letter_grade, "D") == 0) return 1.0;
    if (strcmp(letter_grade, "D-") == 0) return 0.7;
    if (strcmp(letter_grade, "F") == 0) return 0.0;
    
    return -1.0;
}

void numeric_to_letter(double numeric_grade, char *letter_grade) {
    if (letter_grade == NULL) return;
    
    if (numeric_grade >= 93.0) strcpy(letter_grade, "A");
    else if (numeric_grade >= 90.0) strcpy(letter_grade, "A-");
    else if (numeric_grade >= 87.0) strcpy(letter_grade, "B+");
    else if (numeric_grade >= 83.0) strcpy(letter_grade, "B");
    else if (numeric_grade >= 80.0) strcpy(letter_grade, "B-");
    else if (numeric_grade >= 77.0) strcpy(letter_grade, "C+");
    else if (numeric_grade >= 73.0) strcpy(letter_grade, "C");
    else if (numeric_grade >= 70.0) strcpy(letter_grade, "C-");
    else if (numeric_grade >= 67.0) strcpy(letter_grade, "D+");
    else if (numeric_grade >= 63.0) strcpy(letter_grade, "D");
    else if (numeric_grade >= 60.0) strcpy(letter_grade, "D-");
    else strcpy(letter_grade, "F");
}

/* ============================================
 * Date/Time Functions
 * ============================================ */

void get_current_date(char *buffer, size_t size) {
    if (buffer == NULL || size < 11) return;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d", tm_info);
}

void get_current_semester(char *buffer, size_t size) {
    if (buffer == NULL || size < 12) return;
    
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    int year = tm_info->tm_year + 1900;
    int month = tm_info->tm_mon + 1;
    
    /* Fall semester: August-December, Spring semester: January-July */
    if (month >= 8) {
        snprintf(buffer, size, "%d-FALL", year);
    } else {
        snprintf(buffer, size, "%d-SPRING", year);
    }
}

/* ============================================
 * Display Functions
 * ============================================ */

void clear_screen(void) {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void print_line(int length, char character) {
    for (int i = 0; i < length; i++) {
        putchar(character);
    }
    putchar('\n');
}

void print_centered(const char *title, int width) {
    if (title == NULL) return;
    
    int len = strlen(title);
    int padding = (width - len) / 2;
    
    if (padding > 0) {
        for (int i = 0; i < padding; i++) {
            putchar(' ');
        }
    }
    printf("%s\n", title);
}
