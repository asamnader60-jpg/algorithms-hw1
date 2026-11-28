
# Algorithms - Assignment 1

## Author
Essam Jaradat (עיסאם גראדאת)
Individual submission approved by the instructor.

## Project Description
This project solves three course scheduling problems:
- COUNT: Maximize the number of non-overlapping courses.
- ROOMS: Minimize the number of classrooms.
- ENROLLMENTS: Maximize total enrollments.

## Project Files
- Course.h: Course data structure.
- Algorithms.h: Function declarations.
- Algorithms.cpp: Algorithm implementations.
- main.cpp: Input, algorithm execution and output.
- tests.cpp: Automated tests.
- doctest.h: Testing framework.
- testdata/: Input and expected output files.

## Environment
- WSL Ubuntu
- GCC 15.2.0
- C++17
- doctest 2.5.0

## Build and Run

Build the main program:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o scheduler
```

Run the program:

```bash
./scheduler < testdata/sample.in
```

## Automated Tests

```bash
g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests
./tests
```

Test results:
- 8 test cases passed.
- 331 assertions passed.
- 0 failures.

## Input and Output Verification

```bash
./scheduler < testdata/sample.in | diff -u testdata/sample.out -
./scheduler < testdata/empty.in | diff -u testdata/empty.out -
./scheduler < testdata/ties.in | diff -u testdata/ties.out -
```

All three output comparisons passed.
An additional test with six courses was performed.
COUNT: 3 courses, 90 enrollments.
ROOMS: 2 classrooms.
ENROLLMENTS: 3 courses, 120 enrollments.
All results matched the expected output.

## Dependencies
The project uses the C++ standard library and the included doctest.h testing framework.
