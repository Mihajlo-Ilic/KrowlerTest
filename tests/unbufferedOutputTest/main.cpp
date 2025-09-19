// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

TEST(THIRD_TEST)
{
    EXPECT_NE(4, 5);
}

TEST(FOURTH_TEST)
{
    EXPECT_EQ(1 + 1 , 3);
}

TEST(FIFTH_TEST)
{
    EXPECT_FALSE(true);
}

TEST(SIXTH_TEST)
{
    EXPECT_TRUE(1 + 4 == 2);
}

TEST(SEVENTH_TEST)
{
    EXPECT_TRUE(1 + 3 == 2);
}

TEST(EIGHTH_TEST)
{
    EXPECT_TRUE(1 + 2 == 2);
}

TEST(THIRD_TEST2)
{
    EXPECT_NE(4, 5);
}

TEST(FOURTH_TEST2)
{
    EXPECT_EQ(1 + 1 , 3);
}

TEST(FIFTH_TEST2)
{
    EXPECT_FALSE(true);
}

TEST(SIXTH_TEST2)
{
    EXPECT_TRUE(1 + 4 == 2);
}

TEST(SEVENTH_TEST2)
{
    EXPECT_TRUE(1 + 3 == 2);
}

TEST(EIGHTH_TEST2)
{
    EXPECT_TRUE(1 + 2 == 2);
}
 
int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Buffered Output Test" << std::endl;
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