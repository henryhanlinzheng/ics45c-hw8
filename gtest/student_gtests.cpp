// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for split_odd_even. It is graded: the autograder runs it against a
// correct implementation and against several with one bug each. A test is worth something only
// when it passes on the correct implementation and fails on a broken one, so a test that always
// fails (or that tests nothing) earns nothing.
//
// One example is given. Add tests of your own: the order the numbers come out in, the format of
// each file, and the edges (no numbers at all, only odds, only evens, negative numbers).
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "process_numbers.hpp"

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
}

// ADD YOUR TESTS HERE:

TEST(ProcessNumbersTests, OddsAreSpaceSeparatedWithFinalNewline) {
    std::istringstream numbers{"1 3 5"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "1 3 5 \n");
}

TEST(ProcessNumbersTests, OutputIsSortedAscending) {
    std::istringstream numbers{"9 2 7 4 1 8"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "1 7 9 \n");
    EXPECT_EQ(evens.str(), "2\n4\n8\n");
}

TEST(ProcessNumbersTests, DuplicatesAreKept) {
    std::istringstream numbers{"3 2 3 2"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "3 3 \n");
    EXPECT_EQ(evens.str(), "2\n2\n");
}

TEST(ProcessNumbersTests, NegativeOddsGoToOdds) {
    std::istringstream numbers{"-1 -2 -3 0"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "-3 -1 \n");
    EXPECT_EQ(evens.str(), "-2\n0\n");
}

TEST(ProcessNumbersTests, EmptyInput) {
    std::istringstream numbers{""};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, WhitespaceOnlyInput) {
    std::istringstream numbers{"  \n\t "};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OnlyOdds) {
    std::istringstream numbers{"7 5"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "5 7 \n");
    EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OnlyEvens) {
    std::istringstream numbers{"8 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(odds.str(), "\n");
    EXPECT_EQ(evens.str(), "6\n8\n");
}