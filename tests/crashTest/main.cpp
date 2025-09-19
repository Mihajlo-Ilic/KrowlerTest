// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

TEST(BINARY_TEST)
{
    bool a = true;

    EXPECT_EQ(1 + 1, 2);
    EXPECT_EQ(2 * 2, 4);
    EXPECT_EQ(true, a);

    EXPECT_NE(1 + 1, 3);
    EXPECT_GE(4, 4);
    EXPECT_GT(3 * 2, 4);
    EXPECT_LE(2, 2);
    EXPECT_LT(1, 2);
}

TEST(SEGFAULT_TEST)
{
    int* ptr =nullptr;
    ptr[0] = 42; // This will cause a segmentation fault
}

TEST(UNARY_TEST)
{
    bool a = true;

    EXPECT_TRUE(1 + 1 == 2);
    EXPECT_TRUE(2 * 2 == 4);
    EXPECT_TRUE(true);

    EXPECT_FALSE(1 + 1 == 3);
    EXPECT_FALSE(2 * 2 == 5);
    EXPECT_FALSE(false);
    EXPECT_FALSE(!a);
}
 
int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Crash Test" << std::endl;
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