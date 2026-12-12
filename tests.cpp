#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "Algorithms.h"

static bool same(const Course& a, const Course& b) {
    return a.id == b.id && a.start == b.start &&
           a.finish == b.finish && a.enrollments == b.enrollments;
}
static long long sum(const std::vector<Course>& courses) {
    long long total = 0;
    for (const auto& c : courses) total += c.enrollments;
    return total;
}
static void checkRecords(const std::vector<Course>& result,
                         const std::vector<Course>& input) {
    for (std::size_t i = 0; i < result.size(); ++i) {
        bool found = false;
        for (const auto& c : input)
            if (same(result[i], c)) found = true;
        CHECK(found);
        for (std::size_t j = 0; j < i; ++j)
            CHECK(result[i].id != result[j].id);
    }
}
static void checkSchedule(const std::vector<Course>& result,
                          const std::vector<Course>& input) {
    checkRecords(result, input);
    for (std::size_t i = 1; i < result.size(); ++i)
        CHECK(result[i-1].finish <= result[i].start);
}
static void verify(const std::vector<Course>& input) {
    auto sorted = input;
    mergeSort(sorted);
    REQUIRE(sorted.size() == input.size());
    checkRecords(sorted, input);
    for (std::size_t i = 1; i < sorted.size(); ++i) {
        const auto& a = sorted[i-1];
        const auto& b = sorted[i];
        CHECK((a.finish < b.finish ||
              (a.finish == b.finish && (a.start < b.start ||
               (a.start == b.start && a.id < b.id)))));
    }
    auto count = selectCourses(sorted);
    auto dp = selectCoursesDP(sorted);
    auto rooms = allocateClassrooms(input);
    // Legality checks
    checkSchedule(count, input);
    checkSchedule(dp, input);
    std::vector<Course> all;
    for (const auto& room : rooms) {
        CHECK_FALSE(room.empty());
        checkSchedule(room, input);
        for (const auto& c : room) all.push_back(c);
    }
    CHECK(all.size() == input.size());
    checkRecords(all, input);
    // Independent optimality checks for small inputs only
    if (input.size() <= 5) {
        CHECK(count.size() == optimalCountExhaustive(input));
        CHECK(rooms.size() == minClassroomsExhaustive(input));
        CHECK(sum(dp) == optimalEnrollmentsExhaustive(input));
    }
}
TEST_CASE("Empty and single course") {
    verify({});
    verify({{"A",540,600,10}});
}
TEST_CASE("Sample and different objectives") {
    std::vector<Course> c = {{"Algorithms",540,600,4},
        {"Databases",600,660,4},{"Operating_Systems",540,660,11}};
    verify(c);
    mergeSort(c);
    CHECK(selectCourses(c).size() == 2);
    CHECK(sum(selectCoursesDP(c)) == 11);
    CHECK(allocateClassrooms(c).size() == 2);
}
TEST_CASE("Identical times and optimal ties") {
    std::vector<Course> c = {{"Databases",540,600,5},
        {"Algorithms",540,600,5},{"Operating_Systems",600,660,2}};
    verify(c);
    mergeSort(c);
    REQUIRE(c.size() == 3);
    CHECK(c[0].id == "Algorithms");
    auto dp = selectCoursesDP(c);
    REQUIRE(dp.size() == 2);
    CHECK(dp[0].id == "Algorithms");
    auto rooms = allocateClassrooms(c);
    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[0].size() == 2);
    CHECK(rooms[0][1].id == "Operating_Systems");
}
TEST_CASE("All courses overlap") {
    verify({{"A",540,660,10},{"B",550,650,20},
            {"C",560,640,30}});
}
TEST_CASE("Unsorted input and equal endpoints") {
    verify({{"D",660,720,15},{"C",600,660,20},
            {"B",570,660,25},{"A",540,600,10}});
}
TEST_CASE("Classroom reuse and earliest finish") {
    std::vector<Course> c = {{"A",540,620,10},{"B",550,600,20},
        {"C",630,660,30},{"D",660,720,40}};
    verify(c);
    auto rooms = allocateClassrooms(c);
    REQUIRE(rooms.size() == 2);
    REQUIRE(rooms[1].size() == 2);
    CHECK(rooms[1][1].id == "C");
}
TEST_CASE("Incorrect predecessor counterexample") {
    std::vector<Course> c = {{"A",540,600,10},{"B",570,630,5},
        {"C",600,660,20}};
    verify(c);
    mergeSort(c);
    auto dp = selectCoursesDP(c);
    REQUIRE(dp.size() == 2);
    CHECK(dp[0].id == "A");
    CHECK(dp[1].id == "C");
    CHECK(sum(dp) == 30);
}
TEST_CASE("Input larger than five courses") {
    std::vector<Course> c = {{"A",540,600,10},{"B",550,610,20},
        {"C",600,660,30},{"D",610,670,40},
        {"E",660,720,50},{"F",670,730,60}};
    verify(c);
    mergeSort(c);
    CHECK(selectCourses(c).size() == 3);
    CHECK(sum(selectCourses(c)) == 90);
    CHECK(allocateClassrooms(c).size() == 2);
    CHECK(sum(selectCoursesDP(c)) == 120);
}
