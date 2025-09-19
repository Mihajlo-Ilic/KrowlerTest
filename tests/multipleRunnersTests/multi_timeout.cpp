// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>
#include <thread>

TEST(FIRST_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
}

TEST(SECOND_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
}

TEST(THIRD_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
}

TEST(FOURTH_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
}

TEST(FIFTH_TEST)
{
    std::this_thread::sleep_for(std::chrono::seconds(11));
}

TEST(SIXTH_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
}

TEST(SEVENTH_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
}

TEST(EIGHTH_TEST)
{
    EXPECT_TRUE(1 + 1 == 2);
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