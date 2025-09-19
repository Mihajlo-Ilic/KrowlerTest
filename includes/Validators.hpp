// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#ifndef VALIDATORS_HPP
#define VALIDATORS_HPP

#include "TimeMeasureDefines.hpp"
#include "KTestDefines.hpp"
#include "Logger.hpp"

#include <functional>
#include <limits>
#include <cmath>
#include <type_traits>

namespace ktest
{

    namespace hidden
    {
        bool expectTrue(bool expression, const char *file, int line, const char *expressionStr);

        bool expectFalse(bool expression, const char *file, int line, const char *expressionStr);

        template <typename T, typename V>
        bool expectEq(T lhs, V rhs, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = (lhs == rhs);

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_EQ(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? "==" : "!=", rightVal);
            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T, typename V>
        bool expectNe(T lhs, V rhs, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = (lhs != rhs);

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_NE(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? "!=" : "==", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T, typename V>
        bool expectLt(T lhs, V rhs, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = (lhs < rhs);

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_LT(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? "<" : ">=", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T, typename V>
        bool expectLe(T lhs, V rhs, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = (lhs <= rhs);

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_LE(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? "<=" : ">", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T, typename V>
        bool expectGt(T lhs, V rhs, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = (lhs > rhs);

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_GT(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? ">" : "<=", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T, typename V>
        bool expectGe(T lhs, V rhs, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = (lhs >= rhs);

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_GE(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? ">=" : "<", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T>
        bool realNumberCompareEq(T lhs, T rhs, T epsilon, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = false;

            if (std::abs(rhs - lhs) <= epsilon)
                result = true;
            else
                result = std::abs(rhs - lhs) <= epsilon * std::max(std::abs(rhs), std::abs(lhs));

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_FLOAT_EQ_EPS(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? "==" : "!=", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        template <typename T>
        bool realNumberCompareNe(T lhs, T rhs, T epsilon, const char *file, int line, const char *leftStr, const char *rightStr)
        {
            bool result = false;

            if (std::abs(rhs - lhs) <= epsilon)
                result = false;
            else
                result = !(std::abs(rhs - lhs) <= epsilon * std::max(std::abs(rhs), std::abs(lhs)));

            char msg[MESSAGE_MAX_SIZE];
            char leftVal[MESSAGE_MAX_SIZE];
            char rightVal[MESSAGE_MAX_SIZE];

            logValue(leftVal, lhs);
            logValue(rightVal, rhs);

            int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_FLOAT_NE_EPS(%s, %s)\n\tEvaluates to %s %s %s", file, line, leftStr, rightStr, leftVal, result ? "!=" : "==", rightVal);

            if (ret > 0)
            {
                msg[MESSAGE_MAX_SIZE - 3] = '.';
                msg[MESSAGE_MAX_SIZE - 2] = '.';
                msg[MESSAGE_MAX_SIZE - 1] = '.';
            }

            Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
            return result;
        }

        bool expectStringEq(const char *left, const char *right, const char *file, int line, const char *leftStr, const char *rightStr);

        bool expectStringCaseEq(const char *left, const char *right, const char *file, int line, const char *leftStr, const char *rightStr);

        bool expectStringNe(const char *left, const char *right, const char *file, int line, const char *leftStr, const char *rightStr);

        bool expectStringCaseNe(const char *left, const char *right, const char *file, int line, const char *leftStr, const char *rightStr);

        bool expectStdThrow(std::function<void()> func, const char *file, int line, const char *expressionStr);

        bool expectThrow(std::function<void()> func, const char *file, int line, const char *expressionStr);

        bool expectNoThrow(std::function<void()> func, const char *file, int line, const char *expressionStr);

        bool expectException(bool exceptionOccured, const char *file, int line, const char *expressionStr);

        bool expectTimeLe(std::function<void()> func, std::chrono::nanoseconds time, const char *file, int line, const char *expressionStr);

        bool expectTimeGe(std::function<void()> func, std::chrono::nanoseconds time, const char *file, int line, const char *expressionStr);

        bool expectAverageTimeLe(std::function<void()> func, unsigned count, std::chrono::nanoseconds time, const char *file, int line, const char *expressionStr);
    }

#define EXPECT_TRUE(EXPRESSION) ktest::hidden::expectTrue(EXPRESSION, __FILE__, __LINE__, #EXPRESSION);

#define EXPECT_FALSE(EXPRESSION) ktest::hidden::expectFalse(EXPRESSION, __FILE__, __LINE__, #EXPRESSION);

#define EXPECT_EQ(LEFT, RIGHT) ktest::hidden::expectEq(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_NE(LEFT, RIGHT) ktest::hidden::expectNe(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_LT(LEFT, RIGHT) ktest::hidden::expectLt(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_LE(LEFT, RIGHT) ktest::hidden::expectLe(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_GT(LEFT, RIGHT) ktest::hidden::expectGt(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_GE(LEFT, RIGHT) ktest::hidden::expectGe(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_FLOAT_EQ_EPS(LEFT, RIGHT, EPS) ktest::hidden::realNumberCompareEq(LEFT, RIGHT, EPS, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_FLOAT_EQ(LEFT, RIGHT) ktest::hidden::realNumberCompareEq(LEFT, RIGHT, std::numeric_limits<decltype(LEFT)>::epsilon(), __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_FLOAT_NE_EPS(LEFT, RIGHT, EPS) ktest::hidden::realNumberCompareNe(LEFT, RIGHT, EPS, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_FLOAT_NE(LEFT, RIGHT) ktest::hidden::realNumberCompareNe(LEFT, RIGHT, std::numeric_limits<decltype(LEFT)>::epsilon(), __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_STRING_EQ(LEFT, RIGHT) ktest::hidden::expectStringEq(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_STRING_NE(LEFT, RIGHT) ktest::hidden::expectStringNe(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_STRING_CASE_EQ(LEFT, RIGHT) ktest::hidden::expectStringCaseEq(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_STRING_CASE_NE(LEFT, RIGHT) ktest::hidden::expectStringCaseNe(LEFT, RIGHT, __FILE__, __LINE__, #LEFT, #RIGHT);

#define EXPECT_STD_THROW(EXPRESSION) ktest::hidden::expectStdThrow([]() { EXPRESSION; }, __FILE__, __LINE__, #EXPRESSION)

#define EXPECT_THROW(EXPRESSION) ktest::hidden::expectThrow([]() { EXPRESSION; }, __FILE__, __LINE__, #EXPRESSION);

#define EXPECT_NO_THROW(EXPRESSION) ktest::hidden::expectNoThrow([]() { EXPRESSION; }, __FILE__, __LINE__, #EXPRESSION);

#define EXPECT_EXCEPTION(EXPRESSION, EXCEPTION_TYPE)                            \
    try                                                                         \
    {                                                                           \
        {                                                                       \
            EXPRESSION;                                                         \
        }                                                                       \
        ktest::hidden::expectException(false, __FILE__, __LINE__, #EXPRESSION); \
    }                                                                           \
    catch (EXCEPTION_TYPE e)                                                    \
    {                                                                           \
        ktest::hidden::expectException(true, __FILE__, __LINE__, #EXPRESSION);  \
    }

#define EXPECT_TIME_LE(TIME, EXPRESSION) ktest::hidden::expectTimeLe([]() { EXPRESSION; }, TIME, __FILE__, __LINE__, #EXPRESSION);

#define EXPECT_TIME_GE(TIME, EXPRESSION) ktest::hidden::expectTimeGe([]() { EXPRESSION; }, TIME, __FILE__, __LINE__, #EXPRESSION);

#define EXPECT_AVG_TIME_LE(TIME, COUNT, EXPRESSION) ktest::hidden::expectAverageTimeLe([]() { EXPRESSION; }, COUNT, TIME, __FILE__, __LINE__, #EXPRESSION);

}

#endif