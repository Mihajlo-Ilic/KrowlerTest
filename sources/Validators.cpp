// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/Validators.hpp"
#include "../includes/Logger.hpp"

#include <cstring>
#include <chrono>
#include <cstdio>

#ifdef _MSC_VER
    #define strncasecmp _strnicmp
    #define strcasecmp _stricmp
#endif

using namespace ktest::hidden;

bool ktest::hidden::expectTrue(bool expression, const char *file, int line, const char *expressionStr)
{
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_TRUE(%s)\n\tEvaluates to EXPECT_TRUE(%s)", file, line, expressionStr, expression ? "true" : "false");
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }

    Logger::getInstance()->log(msg, expression ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
    
    return expression;
}

bool ktest::hidden::expectFalse(bool expression, const char *file, int line, const char *expressionStr)
{
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_TRUE(%s)\n\tEvaluates to EXPECT_FALSE(%s)", file, line, expressionStr, !expression ? "true" : "false");
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, !expression ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
    
    return expression;
}

bool ktest::hidden::expectStringEq(const char * left, const char * right, const char* file, int line, const char* leftStr, const char* rightStr)
{
    bool equal = strcmp(left, right) == 0;
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STRING_EQ(%s, %s)\n\tEvaluates to \n\t%s\n\t%s", file, line, leftStr, rightStr, left, right);
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, equal ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
    
    return equal;
}

bool ktest::hidden::expectStringNe(const char * left, const char * right, const char* file, int line, const char* leftStr, const char* rightStr)
{
    bool notEqual = strcmp(left, right) != 0;
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STRING_NE(%s, %s)\n\tEvaluates to \n\t%s\n\t%s", file, line, leftStr, rightStr, left, right);
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, notEqual ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
    
    return notEqual;
}

bool ktest::hidden::expectStringCaseEq(const char * left, const char * right, const char* file, int line, const char* leftStr, const char* rightStr)
{
    bool equal = strcasecmp(left, right) == 0;
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STRING_CASE_EQ(%s, %s)\n\tEvaluates to \n\t%s\n\t%s", file, line, leftStr, rightStr, left, right);
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, equal ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
    
    return equal;
}

bool ktest::hidden::expectStringCaseNe(const char * left, const char * right, const char* file, int line, const char* leftStr, const char* rightStr)
{
    bool notEqual = strcasecmp(left, right) != 0;
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STRING_NE(%s, %s)\n\tEvaluates to \n\t%s\n\t%s", file, line, leftStr, rightStr, left, right);
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, notEqual ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);
    
    return notEqual;
}

bool ktest::hidden::expectStdThrow(std::function<void()> func, const char* file, int line, const char* expressionStr)
{
    bool stdExceptionOccured = false;
    char msg[MESSAGE_MAX_SIZE];

    try
    {
        func();
        int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STD_THROW(%s)\n\tDidn't throw std exception", file, line, expressionStr);

        if (ret > 0)
        {
            msg[MESSAGE_MAX_SIZE - 3] = '.';
            msg[MESSAGE_MAX_SIZE - 2] = '.';
            msg[MESSAGE_MAX_SIZE - 1] = '.';
        }
    } catch (std::exception e)
    {
        stdExceptionOccured = true;
        int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STD_THROW(%s)\n\tStd Exception throwed: %s", file, line, expressionStr, e.what());

        if (ret > 0)
        {
            msg[MESSAGE_MAX_SIZE - 3] = '.';
            msg[MESSAGE_MAX_SIZE - 2] = '.';
            msg[MESSAGE_MAX_SIZE - 1] = '.';
        }
    }

    Logger::getInstance()->log(msg, stdExceptionOccured ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return stdExceptionOccured;
}

bool ktest::hidden::expectThrow(std::function<void()> func, const char* file, int line, const char* expressionStr)
{
    bool stdExceptionOccured = false;
    char msg[MESSAGE_MAX_SIZE];

    try
    {
        func();
        int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STD_THROW(%s)\n\tDidn't throw any exception", file, line, expressionStr);

        if (ret > 0)
        {
            msg[MESSAGE_MAX_SIZE - 3] = '.';
            msg[MESSAGE_MAX_SIZE - 2] = '.';
            msg[MESSAGE_MAX_SIZE - 1] = '.';
        }
    } catch (...)
    {
        stdExceptionOccured = true;
        int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STD_THROW(%s)\n\tException throwed", file, line, expressionStr);

        if (ret > 0)
        {
            msg[MESSAGE_MAX_SIZE - 3] = '.';
            msg[MESSAGE_MAX_SIZE - 2] = '.';
            msg[MESSAGE_MAX_SIZE - 1] = '.';
        }
    }

    Logger::getInstance()->log(msg, stdExceptionOccured ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return stdExceptionOccured;
}

bool ktest::hidden::expectNoThrow(std::function<void()> func, const char* file, int line, const char* expressionStr)
{
    bool exceptionOccured = false;
    char msg[MESSAGE_MAX_SIZE];

    try
    {
        func();
        int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STD_THROW(%s)\n\tDidn't throw any exception", file, line, expressionStr);

        if (ret > 0)
        {
            msg[MESSAGE_MAX_SIZE - 3] = '.';
            msg[MESSAGE_MAX_SIZE - 2] = '.';
            msg[MESSAGE_MAX_SIZE - 1] = '.';
        }
    } catch (...)
    {
        exceptionOccured = true;
        int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_STD_THROW(%s)\n\tException throwed", file, line, expressionStr);

        if (ret > 0)
        {
            msg[MESSAGE_MAX_SIZE - 3] = '.';
            msg[MESSAGE_MAX_SIZE - 2] = '.';
            msg[MESSAGE_MAX_SIZE - 1] = '.';
        }
    }

    Logger::getInstance()->log(msg, !exceptionOccured ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return exceptionOccured;
}

bool ktest::hidden::expectException(bool exceptionOccured, const char* file, int line, const char* expressionStr)
{
    char msg[MESSAGE_MAX_SIZE];
    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_EXCEPTION(%s)\n\t%s", file, line, expressionStr, exceptionOccured ? "Exception occured" : "Exception didn't occure");
    
    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, exceptionOccured ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return exceptionOccured;
}

bool ktest::hidden::expectTimeLe(std::function<void()> func, std::chrono::nanoseconds time, const char* file, int line, const char* expressionStr)
{
    char msg[MESSAGE_MAX_SIZE];

    auto startTime = std::chrono::high_resolution_clock::now();
    func();
    auto endTime = std::chrono::high_resolution_clock::now();

    auto difference = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime);
    bool result = difference <= time;

    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_TIME_LE(%s)\n\tTime took %ld", file, line, expressionStr, difference.count());

    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }

    Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return result;
}

bool ktest::hidden::expectTimeGe(std::function<void()> func, std::chrono::nanoseconds time, const char* file, int line, const char* expressionStr)
{
    char msg[MESSAGE_MAX_SIZE];

    auto startTime = std::chrono::high_resolution_clock::now();
    func();
    auto endTime = std::chrono::high_resolution_clock::now();

    auto difference = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime);
    bool result = difference >= time;

    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_TIME_GE(%s)\n\tTime took %ld", file, line, expressionStr, difference.count());

    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }
    
    Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return result;
}

bool ktest::hidden::expectAverageTimeLe(std::function<void()> func, unsigned count, std::chrono::nanoseconds time, const char* file, int line, const char* expressionStr)
{
    char msg[MESSAGE_MAX_SIZE];

    auto startTime = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < count; i++)
        func();
    auto endTime = std::chrono::high_resolution_clock::now();

    auto difference = std::chrono::duration_cast<std::chrono::nanoseconds>(endTime - startTime);
    bool result = (difference.count() / count) <= time.count();

    int ret = snprintf(msg, MESSAGE_MAX_SIZE, "%s:%d\n\tEXPECT_AVERAGE_TIME_LE(%s)\n\tTime took %ld", file, line, expressionStr, difference.count());

    if (ret > 0)
    {
        msg[MESSAGE_MAX_SIZE - 3] = '.';
        msg[MESSAGE_MAX_SIZE - 2] = '.';
        msg[MESSAGE_MAX_SIZE - 1] = '.';
    }

    Logger::getInstance()->log(msg, result ? Logger::PASSED_VERIFICATION : Logger::FAILED_VERIFICATION);

    return result;
}