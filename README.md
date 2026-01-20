# Student Information System

A console-based Student Information System written in C for managing students, courses, professors, enrollments, and grades.

## Features

### Core Features
- **Student Management**: Add, edit, delete, search students
- **Course Management**: Add, edit, delete courses with prerequisites
- **Professor Management**: Add, edit, delete professors
- **Enrollment Management**: Enroll/drop students with prerequisite and capacity checking
- **Grade Management**: Record grades, calculate GPA
- **Reports**: Transcripts, course rosters, professor loads, grade statistics

### Bonus Feature
- **Curriculum Management**: Track degree requirements, check graduation eligibility

## Project Structure

```
StudentInfoSystem/
├── src/
│   ├── main.c          # Program entry point
│   ├── utils.c/.h      # Utility functions
│   ├── student.c/.h    # Student management
│   ├── course.c/.h     # Course management
│   ├── professor.c/.h  # Professor management
│   ├── enrollment.c/.h # Enrollment management
│   ├── grade.c/.h      # Grade management
│   └── menu.c/.h       # Menu system
├── tests/
│   └── test_main.c     # Test suite
├── data/
│   ├── students.csv
│   ├── courses.csv
│   ├── professors.csv
│   ├── enrollments.csv
│   └── grades.csv
├── build.sh            # Build script
└── README.md           # This file
```

## Building the Project

### Prerequisites
- GCC compiler
- Make (optional)

### Build Commands

```bash
# Make the build script executable
chmod +x build.sh

# Build the main program
./build.sh

# Build and run tests
./build.sh run_tests

# Clean build files
./build.sh clean

# Rebuild from scratch
./build.sh rebuild

# Run with valgrind (memory check)
./build.sh valgrind
```

## Running the Program

```bash
# After building
./student_info_system
```

## Data Files

The system uses CSV files for data persistence:

- `students.csv` - Student records
- `courses.csv` - Course information
- `professors.csv` - Professor information
- `enrollments.csv` - Course enrollments
- `grades.csv` - Student grades

## Menu Structure

```
========================================
  STUDENT INFORMATION SYSTEM
========================================
1. Student Management
2. Course Management
3. Professor Management
4. Enrollment Management
5. Grade Management
6. Reports
7. System Options
8. Curriculum Management (Bonus)
0. Exit
```

## Testing

The test suite includes:
- Unit tests for all modules
- Integration tests
- Edge case tests

Run tests with:
```bash
./build.sh run_tests
```

Test results are saved to `tests/test_results.txt`

## Input Validation

The system validates:
- Student ID format (7 digits: YYYYNNN)
- Email format (must contain @ and domain)
- Phone format (XXX-XXXX)
- GPA range (0.0-4.0)
- Semester format (YYYY-FALL or YYYY-SPRING)
- Letter grades (A, A-, B+, B, B-, C+, C, C-, D+, D, D-, F)

## Error Codes

- SUCCESS (0): Operation completed successfully
- ERROR_INVALID_INPUT (-1): Invalid input provided
- ERROR_FILE_NOT_FOUND (-2): File not found
- ERROR_MEMORY_ALLOCATION (-3): Memory allocation failed
- ERROR_DUPLICATE_ENTRY (-4): Duplicate entry exists
- ERROR_NOT_FOUND (-5): Record not found
- ERROR_CAPACITY_FULL (-6): Course capacity full
- ERROR_PREREQUISITE_NOT_MET (-7): Prerequisites not met
- ERROR_ALREADY_ENROLLED (-10): Student already enrolled
- ERROR_NOT_ENROLLED (-11): Student not enrolled

## Author

Mustafa Aydin  
01/16/2025

## License

This project is for educational purposes as part of CSE102 C Programming course.
Also i will repost it ob github for future changes.
