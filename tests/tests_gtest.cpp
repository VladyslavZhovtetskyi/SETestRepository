#include <gtest/gtest.h>
#include <stdexcept>
#include "../src/calculator.h"

// Names follow the pattern TEST(Function, WhatIsChecked).
// EXPECT_NEAR(actual, expected, tolerance) compares numbers with a small error.
// EXPECT_THROW(statement, type) passes if the statement throws this exception type.
// EXPECT_NO_THROW(statement) passes if the statement throws nothing.

// ---------------- validateN ----------------
// -------------------------------------------
TEST(ValidateN, AcceptsMinimumValue2) { 
    EXPECT_NO_THROW(validateN(2)); 
}

TEST(ValidateN, AcceptsLargerValue4) { 
    EXPECT_NO_THROW(validateN(4)); 
}

TEST(ValidateN, AcceptsLargerValue50) { 
    EXPECT_NO_THROW(validateN(50)); 
}

TEST(ValidateN, RejectsValue0) { 
    EXPECT_THROW(validateN(0), std::invalid_argument); 
}

TEST(ValidateN, RejectsValue1) { 
    EXPECT_THROW(validateN(1), std::invalid_argument); 
}

TEST(ValidateN, RejectsNegativeValue) { 
    EXPECT_THROW(validateN(-3), std::invalid_argument); 
}

TEST(ValidateN, RejectsLargeNegativeValue) { 
    EXPECT_THROW(validateN(-50), std::invalid_argument); 
}

// ---------------- validateStep ----------------
// ----------------------------------------------
TEST(ValidateStep, AcceptsLargePositiveInteger) { 
    EXPECT_NO_THROW(validateStep(50.0)); 
}

TEST(ValidateStep, AcceptsPositiveInteger) { 
    EXPECT_NO_THROW(validateStep(2.0)); 
}
TEST(ValidateStep, AcceptsPositiveFloat) { 
    EXPECT_NO_THROW(validateStep(0.5)); 
}

TEST(ValidateStep, AcceptsSmallPositiveDecimal) { 
    EXPECT_NO_THROW(validateStep(0.1)); 
}
TEST(ValidateStep, RejectsZero) { 
    EXPECT_THROW(validateStep(0.0), std::invalid_argument); 

}
TEST(ValidateStep, RejectsSmallNegativeValue) { 
    EXPECT_THROW(validateStep(-0.1), std::invalid_argument); 
}

TEST(ValidateStep, RejectsNegativeValue) { 
    EXPECT_THROW(validateStep(-1.0), std::invalid_argument); 
}

TEST(ValidateStep, RejectsLargeNegativeValue) { 
    EXPECT_THROW(validateStep(-100), std::invalid_argument); 
}

// ---------------- validateXEnd ----------------
// ----------------------------------------------
TEST(ValidateXEnd, AcceptsGreaterEndValue) { 
    EXPECT_NO_THROW(validateXEnd(1.0, 5.0)); 
}

TEST(ValidateXEnd, AcceptsDecimalInterval) { 
    EXPECT_NO_THROW(validateXEnd(-2.5, 3.5)); 
}

TEST(ValidateXEnd, AcceptsEqualValues) { 
    EXPECT_NO_THROW(validateXEnd(3.0, 3.0)); 
}

TEST(ValidateXEnd, AcceptsSmallValue) { 
    EXPECT_NO_THROW(validateXEnd(0.1, 0.15)); 
}

TEST(ValidateXEnd, RejectsSmallerEndValue) { 
    EXPECT_THROW(validateXEnd(5.0, 2.0), std::invalid_argument); 
}

TEST(ValidateXEnd, RejectsNegativeEndValue) { 
    EXPECT_THROW(validateXEnd(5.0, -2.0), std::invalid_argument); 
}
TEST(ValidateXEnd, RejectsSmallerNegativeEndValue) { 
    EXPECT_THROW(validateXEnd(-0.5, -0.51), std::invalid_argument); 
}

// ---------------- parseNumber ----------------
// ---------------------------------------------
TEST(ParseNumber, ConvertsInteger) { 
    EXPECT_NEAR(parseNumber("10"), 10.0, 1e-9); 
}

TEST(ParseNumber, ConvertsDecimal) { 
    EXPECT_NEAR(parseNumber("3.14"), 3.14, 1e-9); 
}

TEST(ParseNumber, ConvertsNegativeNumber) { 
    EXPECT_NEAR(parseNumber("-5.5"), -5.5, 1e-9); 
}

TEST(ParseNumber, RejectsText) { 
    EXPECT_THROW(parseNumber("hello"), std::invalid_argument); 
}

TEST(ParseNumber, RejectsEmptyString) { 
    EXPECT_THROW(parseNumber(""), std::invalid_argument); 
}

TEST(ParseNumber, RejectsCharacter) { 
    EXPECT_THROW(parseNumber("/"), std::invalid_argument); 
}

TEST(ParseNumber, RejectsDot) { 
    EXPECT_THROW(parseNumber("."), std::invalid_argument); 
}

TEST(ParseNumber, RejectsExtraCharacters) { 
    EXPECT_THROW(parseNumber("4abc"), std::invalid_argument); 
}

TEST(ParseNumber, RejectsInfinity) { 
    EXPECT_THROW(parseNumber("inf"), std::invalid_argument); 
}

// ---------------- parseInteger ----------------
// ----------------------------------------------
TEST(ParseInteger, ConvertsPositiveInteger) { 
    EXPECT_EQ(parseInteger("25"), 25); 
}

TEST(ParseInteger, ConvertsNegativeInteger) { 
    EXPECT_EQ(parseInteger("-10"), -10);
}

TEST(ParseInteger, ConvertsLargeNegativeInteger) {
     EXPECT_EQ(parseInteger("-1000"), -1000); 
}

TEST(ParseInteger, ConvertsLargePositiveInteger) { 
    EXPECT_EQ(parseInteger("1000"), 1000); 
}

TEST(ParseInteger, RejectsDecimalNumber) { 
    EXPECT_THROW(parseInteger("3.5"), std::invalid_argument); 
}

TEST(ParseInteger, RejectsText) { 
    EXPECT_THROW(parseInteger("vibecode"), std::invalid_argument); 
}

TEST(ParseInteger, RejectsEmptyString) { 
    EXPECT_THROW(parseInteger(""), std::invalid_argument); 
}

TEST(ParseInteger, RejectsCharacters) { 
    EXPECT_THROW(parseInteger("~"), std::invalid_argument); 
}

TEST(ParseInteger, RejectsExtraCharacters) { 
    EXPECT_THROW(parseInteger("12abc"), std::invalid_argument); 
}

TEST(ParseInteger, RejectsValueOutsideIntRange) { 
    EXPECT_THROW(parseInteger("2147483648"), std::invalid_argument); 
}

TEST(ParseInteger, ConvertsMinimumInt) { 
    EXPECT_EQ(parseInteger("-2147483648"), -2147483648); 
}

TEST(ParseInteger, RejectsValueBelowIntRange) { 
    EXPECT_THROW(parseInteger("-2147483649"), std::invalid_argument); 
}

// ---------------- calculateY ----------------
// --------------------------------------------
TEST(CalculateY, FirstBranchXMinus3N2) { 
    EXPECT_NEAR(calculateY(-3.0, 2), 105.0, 1e-9); 
}

TEST(CalculateY, FirstBranchXMinus4N1) { 
    EXPECT_NEAR(calculateY(-4.0, 1), 85.0, 1e-9); 
}

TEST(CalculateY, SecondBranchX0N2) { 
    EXPECT_NEAR(calculateY(0.0, 2), 2.0, 1e-9); 
}

TEST(CalculateY, BoundaryXMinus2UsesSecondBranch) { 
    EXPECT_NEAR(calculateY(-2.0, 2), 288.0, 1e-9); 
}

TEST(CalculateY, SecondBranchX1N2) { 
    EXPECT_NEAR(calculateY(1.0, 2), 6.0, 1e-9); 
}

TEST(CalculateY, FirstBranchNearBoundary) { 
    EXPECT_NEAR(calculateY(-2.1, 2), 70.98, 1e-9); 
}

TEST(CalculateY, SecondBranchXMinus1N2) { 
    EXPECT_NEAR(calculateY(-1.0, 2), 96.0, 1e-9); 
}

TEST(CalculateY, SecondBranchNearBoundary) { 
    EXPECT_NEAR(calculateY(-1.9, 2), 264.39, 1e-9); 
}

TEST(CalculateY, SecondBranchX0N3) { 
    EXPECT_NEAR(calculateY(0.0, 3), -6.0, 1e-9); 
}