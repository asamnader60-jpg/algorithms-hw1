#include "Algorithms.h"

static bool comesBefore(const Course& a,
                        const Course& b,
                        bool byStart) {
    if (byStart) {
        if (a.start != b.start)
            return a.start < b.start;

        if (a.finish != b.finish)
            return a.finish < b.finish;
    } else {
        if (a.finish != b.finish)
            return a.finish < b.finish;

        if (a.start != b.start)
            return a.start < b.start;
    }

    return a.id < b.id;
}

static void merge(std::vector<Course>& A,
                  int p, int q, int r,
                  bool byStart) {
    std::vector<Course> L;
    std::vector<Course> R;

    for (int i = p; i <= q; i++)
        L.push_back(A[i]);

    for (int j = q + 1; j <= r; j++)
        R.push_back(A[j]);

    std::size_t i = 0;
    std::size_t j = 0;
    int k = p;

    while (i < L.size() && j < R.size()) {
        if (!comesBefore(R[j], L[i], byStart)) {
            A[k] = L[i];
            i++;
        } else {
            A[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < L.size()) {
        A[k] = L[i];
        i++;
        k++;
    }

    while (j < R.size()) {
        A[k] = R[j];
        j++;
        k++;
    }
}

static void mergeSortRecursive(
    std::vector<Course>& A,
    int p, int r, bool byStart) {

    if (p < r) {
        int q = p + (r - p) / 2;

        mergeSortRecursive(A, p, q, byStart);
        mergeSortRecursive(A, q + 1, r, byStart);

        merge(A, p, q, r, byStart);
    }
}

void mergeSort(std::vector<Course>& courses) {
    if (!courses.empty()) {
        mergeSortRecursive(
            courses, 0,
            static_cast<int>(courses.size()) - 1,
            false);
    }
}

std::vector<Course> selectCourses(
    const std::vector<Course>& sortedCourses) {

    std::size_t n = sortedCourses.size();
    std::vector<Course> A;

    if (n == 0)
        return A;

    A.push_back(sortedCourses[0]);
    std::size_t j = 0;

    for (std::size_t i = 1; i < n; i++) {
        if (sortedCourses[i].start >=
            sortedCourses[j].finish) {

            A.push_back(sortedCourses[i]);
            j = i;
        }
    }

    return A;
}

std::vector<std::vector<Course>> allocateClassrooms(
    const std::vector<Course>& courses) {

    std::vector<Course> sortedCourses = courses;
    std::vector<std::vector<Course>> rooms;
    std::vector<int> finishTimes;

    if (sortedCourses.empty())
        return rooms;

    mergeSortRecursive(
        sortedCourses, 0,
        static_cast<int>(sortedCourses.size()) - 1,
        true);

    for (const Course& course : sortedCourses) {
        int bestRoom = -1;

        for (std::size_t j = 0; j < rooms.size(); j++) {
            if (finishTimes[j] <= course.start) {
                if (bestRoom == -1 ||
                    finishTimes[j] < finishTimes[bestRoom]) {

                    bestRoom = static_cast<int>(j);
                }
            }
        }

        if (bestRoom == -1) {
            rooms.push_back({course});
            finishTimes.push_back(course.finish);
        } else {
            rooms[bestRoom].push_back(course);
            finishTimes[bestRoom] = course.finish;
        }
    }

    return rooms;
}

std::vector<Course> selectCoursesDP(
    const std::vector<Course>& sortedCourses) {

    int n = static_cast<int>(sortedCourses.size());

    std::vector<int> p(n + 1, 0);
    std::vector<long long> OPT(n + 1, 0);

    for (int j = 1; j <= n; j++) {
        for (int i = j - 1; i >= 1; i--) {
            if (sortedCourses[i - 1].finish <=
                sortedCourses[j - 1].start) {

                p[j] = i;
                break;
            }
        }
    }

    OPT[0] = 0;

    for (int j = 1; j <= n; j++) {
        long long include =
            sortedCourses[j - 1].enrollments
            + OPT[p[j]];

        long long exclude = OPT[j - 1];

        if (include > exclude)
            OPT[j] = include;
        else
            OPT[j] = exclude;
    }

    std::vector<Course> A;

    int j = n;

    while (j > 0) {
        long long include =
            sortedCourses[j - 1].enrollments
            + OPT[p[j]];

        if (include > OPT[j - 1]) {
            A.push_back(sortedCourses[j - 1]);
            j = p[j];
        } else {
            j--;
        }
    }

    std::vector<Course> result;

    for (int i = static_cast<int>(A.size()) - 1;
         i >= 0; i--) {
        result.push_back(A[i]);
    }

    return result;
}

static bool overlap(const Course& a,
                    const Course& b) {
    return a.start < b.finish &&
           b.start < a.finish;
}

static bool validSubset(
    const std::vector<Course>& A) {

    for (std::size_t i = 0; i < A.size(); i++) {
        for (std::size_t j = i + 1; j < A.size(); j++) {
            if (overlap(A[i], A[j]))
                return false;
        }
    }

    return true;
}

static void exhaustiveSubsets(
    const std::vector<Course>& courses,
    std::size_t i,
    std::vector<Course>& A,
    std::size_t& bestCount,
    long long& bestEnrollments) {

    if (i == courses.size()) {
        if (validSubset(A)) {
            if (A.size() > bestCount)
                bestCount = A.size();

            long long sum = 0;

            for (const Course& course : A)
                sum += course.enrollments;

            if (sum > bestEnrollments)
                bestEnrollments = sum;
        }

        return;
    }

    exhaustiveSubsets(
        courses, i + 1, A,
        bestCount, bestEnrollments);

    A.push_back(courses[i]);

    exhaustiveSubsets(
        courses, i + 1, A,
        bestCount, bestEnrollments);

    A.pop_back();
}

std::size_t optimalCountExhaustive(
    const std::vector<Course>& courses) {

    std::vector<Course> A;
    std::size_t bestCount = 0;
    long long bestEnrollments = 0;

    exhaustiveSubsets(
        courses, 0, A,
        bestCount, bestEnrollments);

    return bestCount;
}

long long optimalEnrollmentsExhaustive(
    const std::vector<Course>& courses) {

    std::vector<Course> A;
    std::size_t bestCount = 0;
    long long bestEnrollments = 0;

    exhaustiveSubsets(
        courses, 0, A,
        bestCount, bestEnrollments);

    return bestEnrollments;
}

static void exhaustiveRooms(
    const std::vector<Course>& courses,
    std::size_t i,
    std::vector<std::vector<Course>>& rooms,
    std::size_t& best) {

    if (i == courses.size()) {
        for (const auto& room : rooms) {
            if (!validSubset(room))
                return;
        }

        if (rooms.size() < best)
            best = rooms.size();

        return;
    }

    for (std::size_t j = 0; j < rooms.size(); j++) {
        rooms[j].push_back(courses[i]);

        exhaustiveRooms(
            courses, i + 1, rooms, best);

        rooms[j].pop_back();
    }

    rooms.push_back({courses[i]});

    exhaustiveRooms(
        courses, i + 1, rooms, best);

    rooms.pop_back();
}

std::size_t minClassroomsExhaustive(
    const std::vector<Course>& courses) {

    std::vector<std::vector<Course>> rooms;
    std::size_t best = courses.size();

    exhaustiveRooms(courses, 0, rooms, best);

    return best;
}