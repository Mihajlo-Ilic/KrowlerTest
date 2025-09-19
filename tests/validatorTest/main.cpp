// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

bool unaryFunc(bool result)
{
    return result;
}

TEST(UNARY_TEST)
{
    bool a = true;
    EXPECT_TRUE(1);
    EXPECT_TRUE(1 + 1 == 2);
    EXPECT_TRUE(2 * 2 == 4);
    EXPECT_TRUE(true);
    EXPECT_TRUE(unaryFunc(true));

    EXPECT_FALSE(1 + 1 == 3);
    EXPECT_FALSE(2 * 2 == 5);
    EXPECT_FALSE(false);
    EXPECT_FALSE(!a);
    EXPECT_FALSE(unaryFunc(false));
}

TEST(BINARY_TEST)
{
    bool a = true;

    EXPECT_EQ(1 + 1, 2);
    EXPECT_EQ(2 * 2, 4);
    EXPECT_EQ(true, a);

    int ___leftStr = 2;
    int ___rightStr = 2;

    long long l = 1231241;
    int b = 1231241;

    EXPECT_EQ(l, b);

    EXPECT_EQ(___leftStr, ___rightStr);

    EXPECT_EQ(unaryFunc(true), true);

    EXPECT_NE(1 + 1, 3);
    EXPECT_GE(4, 4);
    EXPECT_GT(3 * 2, 4);
    EXPECT_LE(2, 2);
    EXPECT_LT(1, 2);
}

TEST(STRING_TEST)
{
    const char* str1 = "Hello";
    const char* str2 = "World";
    const char* str3 = "Hello";

    EXPECT_STRING_EQ(str1, str3);
    EXPECT_STRING_NE(str1, str2);
    EXPECT_STRING_CASE_EQ("hello", "HELLO");
    EXPECT_STRING_CASE_NE("hello", "WORLD");

    EXPECT_STRING_EQ("Test String", "Test String");
    EXPECT_STRING_NE("Test String", "Another String");
}

TEST(DECIMAL_TEST)
{
    float val1 = 0.1 * 3;
    float val2 = 0.3;
    float val3 = 0.3001;

    EXPECT_FLOAT_EQ_EPS(val1, val2, 0.0001f);
    EXPECT_FLOAT_NE_EPS(val1, val3, 0.00001f);

    EXPECT_FLOAT_EQ_EPS(0.00300f, 0.00301f, 0.0001f);
    EXPECT_FLOAT_NE_EPS(0.00300f, 0.00301f, 0.00001f);

    EXPECT_FLOAT_EQ_EPS(0.00300, 0.00301, 0.0001);
    EXPECT_FLOAT_NE_EPS(0.00300, 0.00301, 0.00001);
}

TEST(EXCEPTIONS_TEST)
{
    EXPECT_THROW({
        throw std::runtime_error("This is a test exception");
    });

    EXPECT_NO_THROW({
        // Code that is expected not to throw an exception
    });

    EXPECT_EXCEPTION({
        throw std::runtime_error("This is a test exception");
    }, std::runtime_error);
}
 
int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Validator Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    auto result = runner->runTests();
    if (result != EXIT_SUCCESS)
    {
        std::cout << "[ FAILED ] Some validations failed" << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "[ PASSED ] All validations passed successfully" << std::endl;
    return result;
}