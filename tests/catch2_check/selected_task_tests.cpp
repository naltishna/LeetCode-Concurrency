#include <catch2/catch_test_macros.hpp>

#include "../support/test_suites.h"

TEST_CASE("Selected LeetCode task tests", "[tasks]") {
    tests::run_concurrency_tests();
}
