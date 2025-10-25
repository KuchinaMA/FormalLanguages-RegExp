#include <gtest/gtest.h>
#include <string>
#include <set>
#include "regex_solver.hpp"

::testing::AssertionResult SetsEqual(const std::set<int>& expected, const std::set<int>& actual) {
    if (expected == actual) {
        return ::testing::AssertionSuccess();
    } else {
        return ::testing::AssertionFailure() 
            << "Expected: " << ::testing::PrintToString(expected)
            << ", Actual: " << ::testing::PrintToString(actual);
    }
}

class RegexSolverTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};


TEST_F(RegexSolverTest, ValidateRegex_ValidExpressions) {
    EXPECT_NO_THROW(validate_regex("ab+"));
    EXPECT_NO_THROW(validate_regex("ab."));
    EXPECT_NO_THROW(validate_regex("a*"));
    EXPECT_NO_THROW(validate_regex("ab+c."));
    EXPECT_NO_THROW(validate_regex("ab.*"));
    EXPECT_NO_THROW(validate_regex("1"));
    EXPECT_NO_THROW(validate_regex("abc..")); 
    EXPECT_NO_THROW(validate_regex("ab.c.")); 
    EXPECT_NO_THROW(validate_regex("aa.")); 
    EXPECT_NO_THROW(validate_regex("a1.")); 
    EXPECT_NO_THROW(validate_regex("1a."));
    EXPECT_NO_THROW(validate_regex("11."));
    EXPECT_NO_THROW(validate_regex("a1+"));
    EXPECT_NO_THROW(validate_regex("1a+"));
    EXPECT_NO_THROW(validate_regex("11+"));
}

TEST_F(RegexSolverTest, ValidateRegex_InvalidExpressions) {
    EXPECT_THROW(validate_regex(""), std::runtime_error);
    EXPECT_THROW(validate_regex("ab"), std::runtime_error);
    EXPECT_THROW(validate_regex("a+"), std::runtime_error);
    EXPECT_THROW(validate_regex("*"), std::runtime_error);
    EXPECT_THROW(validate_regex("abc"), std::runtime_error);
    EXPECT_THROW(validate_regex("."), std::runtime_error);
    EXPECT_THROW(validate_regex("+"), std::runtime_error);
    EXPECT_THROW(validate_regex("a."), std::runtime_error);
    EXPECT_THROW(validate_regex("x"), std::runtime_error);
    EXPECT_THROW(validate_regex("abc+"), std::runtime_error);
    EXPECT_THROW(validate_regex("ab.*+"), std::runtime_error);
    EXPECT_THROW(validate_regex("a*b"), std::runtime_error);
    EXPECT_THROW(validate_regex("a b"), std::runtime_error);
    EXPECT_THROW(validate_regex("a."), std::runtime_error);
}

TEST_F(RegexSolverTest, ValidateRegex_ComplexInvalid) {
    EXPECT_THROW(validate_regex(".."), std::runtime_error);
    EXPECT_THROW(validate_regex("++"), std::runtime_error);
    EXPECT_THROW(validate_regex("**"), std::runtime_error);
    EXPECT_THROW(validate_regex(".+*"), std::runtime_error);
    EXPECT_THROW(validate_regex("a.b"), std::runtime_error);
    EXPECT_THROW(validate_regex("a+b"), std::runtime_error);
}

TEST_F(RegexSolverTest, MakeSymbol_AllCases) {

    Language lang = make_symbol('a', 'a');
    EXPECT_TRUE(SetsEqual({1}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('b', 'a');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('c', 'a');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('1', 'a');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_TRUE(lang.has_empty);

    lang = make_symbol('a', 'b');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('b', 'b');
    EXPECT_TRUE(SetsEqual({1}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('c', 'b');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('1', 'b');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_TRUE(lang.has_empty);

    lang = make_symbol('a', 'c');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('b', 'c');
    EXPECT_TRUE(SetsEqual({0}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
    
    lang = make_symbol('c', 'c');
    EXPECT_TRUE(SetsEqual({1}, lang.counts));
    EXPECT_FALSE(lang.has_empty);
}

TEST_F(RegexSolverTest, ConcatLanguages_EdgeCases) {
    
    Language a, b, result;

    a.counts = {}; a.has_empty = true;
    b.counts = {}; b.has_empty = true;
    result = concat_languages(a, b);
    EXPECT_TRUE(result.counts.empty());
    EXPECT_TRUE(result.has_empty);

    a.counts = {}; a.has_empty = true;
    b.counts = {1, 2}; b.has_empty = false;
    result = concat_languages(a, b);
    EXPECT_TRUE(SetsEqual({1, 2}, result.counts));
    EXPECT_FALSE(result.has_empty);

    a.counts = {0, 2}; a.has_empty = true;
    b.counts = {1, 3}; b.has_empty = false;
    result = concat_languages(a, b);
    EXPECT_TRUE(SetsEqual({1, 3, 5}, result.counts));
    EXPECT_FALSE(result.has_empty);

    a.counts = {0, 1}; a.has_empty = true;
    b.counts = {0, 2}; b.has_empty = true;
    result = concat_languages(a, b);
    EXPECT_TRUE(SetsEqual({0, 1, 2, 3}, result.counts));
    EXPECT_TRUE(result.has_empty);
}

TEST_F(RegexSolverTest, UniteLanguages_EdgeCases) {
    
    Language a, b, result;

    a.counts = {}; a.has_empty = false;
    b.counts = {}; b.has_empty = false;
    result = unite_languages(a, b);
    EXPECT_TRUE(result.counts.empty());
    EXPECT_FALSE(result.has_empty);

    a.counts = {}; a.has_empty = false;
    b.counts = {1, 2}; b.has_empty = true;
    result = unite_languages(a, b);
    EXPECT_TRUE(SetsEqual({1, 2}, result.counts));
    EXPECT_TRUE(result.has_empty);

    a.counts = {0, 2, 4}; a.has_empty = false;
    b.counts = {1, 3, 5}; b.has_empty = false;
    result = unite_languages(a, b);
    EXPECT_TRUE(SetsEqual({0, 1, 2, 3, 4, 5}, result.counts));
    EXPECT_FALSE(result.has_empty);

    a.counts = {0, 1, 2}; a.has_empty = true;
    b.counts = {1, 2, 3}; b.has_empty = false;
    result = unite_languages(a, b);
    EXPECT_TRUE(SetsEqual({0, 1, 2, 3}, result.counts));
    EXPECT_TRUE(result.has_empty);
}

TEST_F(RegexSolverTest, StarLanguage_EdgeCases) {
    
    Language a, result;

    a.counts = {0}; a.has_empty = true;
    result = star_language(a, 5);
    EXPECT_TRUE(SetsEqual({0}, result.counts));
    EXPECT_TRUE(result.has_empty);

    a.counts = {1, 2}; a.has_empty = false;
    result = star_language(a, 4);
    EXPECT_TRUE(result.has_empty);
    EXPECT_NE(result.counts.find(0), result.counts.end()); 
    EXPECT_NE(result.counts.find(1), result.counts.end());
    EXPECT_NE(result.counts.find(2), result.counts.end());
    EXPECT_NE(result.counts.find(3), result.counts.end());
    EXPECT_NE(result.counts.find(4), result.counts.end());

    a.counts = {0}; a.has_empty = false;
    result = star_language(a, 3);
    EXPECT_TRUE(SetsEqual({0}, result.counts));
    EXPECT_TRUE(result.has_empty);

    a.counts = {2}; a.has_empty = false;
    result = star_language(a, 6);
    EXPECT_TRUE(result.has_empty);
    EXPECT_NE(result.counts.find(0), result.counts.end());
    EXPECT_NE(result.counts.find(2), result.counts.end()); 
    EXPECT_NE(result.counts.find(4), result.counts.end());
    EXPECT_NE(result.counts.find(6), result.counts.end());
}

TEST_F(RegexSolverTest, SolveRegex_ComplexExpressions) {

    EXPECT_TRUE(solve_regex("a**", 'a', 0));
    EXPECT_TRUE(solve_regex("a**", 'a', 1));
    EXPECT_TRUE(solve_regex("a**", 'a', 2));

    EXPECT_TRUE(solve_regex("ab.c.", 'a', 1));
    EXPECT_TRUE(solve_regex("ab.ca.+", 'a', 1));
    EXPECT_TRUE(solve_regex("ab+c.", 'a', 1));

    EXPECT_TRUE(solve_regex("1a.", 'a', 1)); 
    EXPECT_TRUE(solve_regex("a1.", 'a', 1));
    EXPECT_TRUE(solve_regex("11.", 'a', 0));

    EXPECT_TRUE(solve_regex("ab+c.*", 'a', 1));
    EXPECT_TRUE(solve_regex("a*b+", 'a', 0)); 
    EXPECT_TRUE(solve_regex("ab.*c+", 'a', 1));
}

TEST_F(RegexSolverTest, SolveRegex_VariousCounts) {

    EXPECT_TRUE(solve_regex("a*", 'a', 0));
    EXPECT_TRUE(solve_regex("a*", 'a', 1));
    EXPECT_TRUE(solve_regex("a*", 'a', 2));
    EXPECT_TRUE(solve_regex("a*", 'a', 3));
    EXPECT_TRUE(solve_regex("a*", 'a', 4));
    EXPECT_TRUE(solve_regex("a*", 'a', 5));

    EXPECT_FALSE(solve_regex("a", 'a', 0));
    EXPECT_FALSE(solve_regex("a", 'a', 2));
    EXPECT_FALSE(solve_regex("aa.", 'a', 1));
    EXPECT_FALSE(solve_regex("aa.", 'a', 3));
    EXPECT_FALSE(solve_regex("ab.", 'a', 2));
}

TEST_F(RegexSolverTest, SolveRegex_DifferentTargetLetters) {

    EXPECT_TRUE(solve_regex("abc..", 'a', 1));
    EXPECT_TRUE(solve_regex("abc..", 'b', 1));
    EXPECT_TRUE(solve_regex("abc..", 'c', 1));
    
    EXPECT_FALSE(solve_regex("abc..", 'a', 2));
    EXPECT_FALSE(solve_regex("abc..", 'b', 2));
    EXPECT_FALSE(solve_regex("abc..", 'c', 2));

    EXPECT_TRUE(solve_regex("ab+", 'a', 1));
    EXPECT_TRUE(solve_regex("ab+", 'b', 1));
    EXPECT_TRUE(solve_regex("ab+", 'a', 0));
    EXPECT_TRUE(solve_regex("ab+", 'b', 0));
}

TEST_F(RegexSolverTest, SolveRegex_StackErrors) {

    EXPECT_THROW(solve_regex("a", 'a', -1), std::runtime_error);
}

TEST_F(RegexSolverTest, SolveRegex_NestedExpressions) {

    EXPECT_TRUE(solve_regex("a*b+*", 'a', 0));
    EXPECT_TRUE(solve_regex("a*b+*", 'a', 1));
    EXPECT_TRUE(solve_regex("a*b+*", 'a', 2));
    EXPECT_TRUE(solve_regex("a*b+*", 'b', 0));
    EXPECT_TRUE(solve_regex("a*b+*", 'b', 1));

    EXPECT_TRUE(solve_regex("abc+*.", 'a', 1));
    EXPECT_TRUE(solve_regex("abc+*.", 'a', 1));

    EXPECT_TRUE(solve_regex("a1+*", 'a', 0));
    EXPECT_TRUE(solve_regex("a1+*", 'a', 1));
    EXPECT_TRUE(solve_regex("a1+*", 'a', 2));
}

TEST_F(RegexSolverTest, SolveRegex_StarBoundaries) {

    Language a;
    a.counts = {1}; a.has_empty = false;
    Language result = star_language(a, 10);

    for (int i = 0; i <= 10; i++) {
        EXPECT_NE(result.counts.find(i), result.counts.end()) << "Count " << i << " should be in star language";
    }
}

class RegexSolveParamTest : public ::testing::TestWithParam<std::tuple<std::string, char, int, bool>> {};

TEST_P(RegexSolveParamTest, VariousPatterns) {
    auto [regex, letter, count, expected] = GetParam();
    EXPECT_EQ(solve_regex(regex, letter, count), expected);
}

INSTANTIATE_TEST_SUITE_P(
    RegexPatterns,
    RegexSolveParamTest,
    ::testing::Values(
        std::make_tuple("a", 'a', 1, true),
        std::make_tuple("a", 'a', 2, false),
        std::make_tuple("b", 'a', 0, true),
        std::make_tuple("b", 'a', 1, false),
        std::make_tuple("1", 'a', 0, true),
        std::make_tuple("1", 'a', 1, false),

        std::make_tuple("ab+", 'a', 1, true),
        std::make_tuple("ab+", 'a', 0, true),
        std::make_tuple("ab+", 'a', 2, false),
        std::make_tuple("aa+", 'a', 1, true),
        std::make_tuple("aa+", 'a', 2, false),

        std::make_tuple("ab.", 'a', 1, true),
        std::make_tuple("ab.", 'a', 2, false),
        std::make_tuple("aa.", 'a', 2, true),
        std::make_tuple("aa.", 'a', 1, false),
        std::make_tuple("a1.", 'a', 1, true),
        std::make_tuple("1a.", 'a', 1, true),

        std::make_tuple("a*", 'a', 0, true),
        std::make_tuple("a*", 'a', 1, true),
        std::make_tuple("a*", 'a', 2, true),
        std::make_tuple("a*", 'a', 3, true),
        std::make_tuple("a*", 'a', 10, true),
        std::make_tuple("b*", 'a', 0, true),
        std::make_tuple("b*", 'a', 1, false),
        
        std::make_tuple("ab.c.", 'a', 1, true), 
        std::make_tuple("ab.ca.+", 'a', 1, true), 
        std::make_tuple("ab+c.", 'a', 1, true),
        std::make_tuple("a*b+", 'a', 0, true), 
        std::make_tuple("a*b+", 'a', 1, true) 
    )
);

TEST_F(RegexSolverTest, SolveRegex_SpecificBugs) {

    EXPECT_TRUE(solve_regex("1*", 'a', 0));
    EXPECT_FALSE(solve_regex("1*", 'a', 1));

    EXPECT_TRUE(solve_regex("11+", 'a', 0));
    EXPECT_FALSE(solve_regex("11+", 'a', 1));

    EXPECT_TRUE(solve_regex("1a+", 'a', 0));
    EXPECT_TRUE(solve_regex("1a+", 'a', 1));
    EXPECT_FALSE(solve_regex("1a+", 'a', 2));
}