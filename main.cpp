#include "Algorithms.h"
#include <iostream>

static void printCourse(const Course& course) {
    std::cout << course.id << " "
              << course.start << " "
              << course.finish << " "
              << course.enrollments << "\n";
}

static void printSelection(
    const std::vector<Course>& courses) {

    long long sum = 0;

    for (const Course& course : courses)
        sum += course.enrollments;

    std::cout << courses.size()
              << " " << sum << "\n";

    for (const Course& course : courses)
        printCourse(course);
}

int main() {
    int n;
    std::cin >> n;

    std::vector<Course> courses(n);

    for (int i = 0; i < n; i++) {
        std::cin >> courses[i].id
                 >> courses[i].start
                 >> courses[i].finish
                 >> courses[i].enrollments;
    }

    std::vector<Course> sortedCourses = courses;

    mergeSort(sortedCourses);

    std::vector<Course> count =
        selectCourses(sortedCourses);

    std::vector<std::vector<Course>> rooms =
        allocateClassrooms(courses);

    std::vector<Course> enrollments =
        selectCoursesDP(sortedCourses);

    std::cout << "COUNT\n";
    printSelection(count);

    std::cout << "ROOMS\n";
    std::cout << rooms.size() << "\n";

    for (std::size_t i = 0; i < rooms.size(); i++) {
        for (const Course& course : rooms[i]) {
            std::cout << i + 1 << " ";
            printCourse(course);
        }
    }

    std::cout << "ENROLLMENTS\n";
    printSelection(enrollments);

    return 0;
}