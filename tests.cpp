// Unit tests for Laboratory work 5 "Testing of code" (Variant 5)
// Naming convention (per manual p. 58): testedFunction_functionArguments_expectedResult
// Executed by: Demchenko M. O., group KN-226e
#include <gtest/gtest.h>
#include <cmath>
#include <sstream>
#include <string>

#include "calculator.h"

// ---- calcY tests (SRS TC-01, TC-02, TC-03) ----

TEST(calcY_Tests, calcY_getNeg1and2_1_5returned) {
    double expected = 1.5;
    double actual = calcY(-1.0, 2);
    EXPECT_NEAR(expected, actual, 1e-9);
}

TEST(calcY_Tests, calcY_get0and2_0_111111returned) {
    double expected = 1.0 / 9.0;
    double actual = calcY(0.0, 2);
    EXPECT_NEAR(expected, actual, 1e-9);
}

TEST(calcY_Tests, calcY_get1and2_1_071429returned) {
    double expected = 15.0 / 14.0;
    double actual = calcY(1.0, 2);
    EXPECT_NEAR(expected, actual, 1e-9);
}

TEST(calcY_Tests, calcY_get2and2_2_05returned) {
    double expected = 2.05;
    double actual = calcY(2.0, 2);
    EXPECT_NEAR(expected, actual, 1e-9);
}

TEST(calcY_Tests, calcY_getNeg0_5and3_22_5returned) {
    double expected = 22.5;
    double actual = calcY(-0.5, 3);
    EXPECT_NEAR(expected, actual, 1e-9);
}

TEST(calcY_Tests, calcY_get0_5and3_0_527762returned) {
    double expected = 1825.0 / 3458.0;
    double actual = calcY(0.5, 3);
    EXPECT_NEAR(expected, actual, 1e-9);
}

TEST(calcY_Tests, calcY_getNeg1and150_overflowReturned) {
    double actual = calcY(-1.0, 150);
    EXPECT_FALSE(std::isfinite(actual));
}

TEST(calcY_Tests, calcY_get0and1000_0returned) {
    double expected = 0.0;
    double actual = calcY(0.0, 1000);
    EXPECT_NEAR(expected, actual, 1e-12);
}

// ---- checkValidParams tests (SRS TC-04, TC-05) ----

TEST(checkValidParams_Tests, checkValidParams_getValidData_exceptionNotThrown) {
    Data d{-1.0, 2.0, 1.0, 2};
    EXPECT_NO_THROW(checkValidParams(d));
}

TEST(checkValidParams_Tests, checkValidParams_get999Range_exceptionNotThrown) {
    Data d{0.0, 999.0, 1.0, 1};
    EXPECT_NO_THROW(checkValidParams(d));
}

TEST(checkValidParams_Tests, checkValidParams_get1000Range_exceptionThrown) {
    Data d{0.0, 1000.0, 1.0, 1};
    EXPECT_THROW(checkValidParams(d), const char*);
}

TEST(checkValidParams_Tests, checkValidParams_getXEndLessThanXStart_exceptionThrown) {
    Data d{5.0, 1.0, 1.0, 2};
    EXPECT_THROW(checkValidParams(d), const char*);
}

TEST(checkValidParams_Tests, checkValidParams_getZeroDx_exceptionThrown) {
    Data d{0.0, 2.0, 0.0, 2};
    EXPECT_THROW(checkValidParams(d), const char*);
}

TEST(checkValidParams_Tests, checkValidParams_getN1001_exceptionThrown) {
    Data d{0.0, 2.0, 1.0, 1001};
    EXPECT_THROW(checkValidParams(d), const char*);
}

// ---- checkValidN & input parsing tests (SRS TC-04) ----

TEST(checkValidInput_Tests, checkValidN_getFractional1_5_exceptionThrown) {
    EXPECT_THROW(checkValidN(1.5), const char*);
}

TEST(checkValidInput_Tests, checkValidInput_getFailedStream_exceptionThrown) {
    std::istringstream bad("abc");
    int x = 0;
    bad >> x;
    EXPECT_THROW(checkValidInput(bad), const char*);
}

TEST(checkValidInput_Tests, parseDouble_getCommaDecimal_exceptionThrown) {
    EXPECT_THROW(parseDouble("0,5"), const char*);
}

TEST(checkValidInput_Tests, parseDouble_getValidNeg2_5_minus2_5returned) {
    EXPECT_DOUBLE_EQ(-2.5, parseDouble(" -2.5 "));
}