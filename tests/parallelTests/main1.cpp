// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>
#include <thread>
#include <vector>

TEST(FIRST_TEST)
{
    std::vector<std::thread> threads;

    for (int i = 0; i < 10; i++)
        threads.emplace_back([](){
            EXPECT_EQ(1, 1);
            EXPECT_EQ(2, 2);
            EXPECT_EQ(3, 3);
            EXPECT_EQ(4, 4);
            EXPECT_EQ(5, 5);
            EXPECT_EQ(6, 6);
            EXPECT_EQ(7, 7);
            EXPECT_EQ(8, 8);
            EXPECT_EQ(9, 9);
            EXPECT_EQ(10, 10);

            EXPECT_EQ(1, 1);
            EXPECT_EQ(2, 2);
            EXPECT_EQ(3, 3);
            EXPECT_EQ(4, 4);
            EXPECT_EQ(5, 5);
            EXPECT_EQ(6, 6);
            EXPECT_EQ(7, 7);
            EXPECT_EQ(8, 8);
            EXPECT_EQ(9, 9);
            EXPECT_EQ(10, 10);

            EXPECT_EQ(1, 1);
            EXPECT_EQ(2, 2);
            EXPECT_EQ(3, 3);
            EXPECT_EQ(4, 4);
            EXPECT_EQ(5, 5);
            EXPECT_EQ(6, 6);
            EXPECT_EQ(7, 7);
            EXPECT_EQ(8, 8);
            EXPECT_EQ(9, 9);
            EXPECT_EQ(10, 10);

            EXPECT_EQ(1, 1);
            EXPECT_EQ(2, 2);
            EXPECT_EQ(3, 3);
            EXPECT_EQ(4, 4);
            EXPECT_EQ(5, 5);
            EXPECT_EQ(6, 6);
            EXPECT_EQ(7, 7);
            EXPECT_EQ(8, 8);
            EXPECT_EQ(9, 9);
            EXPECT_EQ(10, 10);

            EXPECT_EQ(1, 1);
            EXPECT_EQ(2, 2);
            EXPECT_EQ(3, 3);
            EXPECT_EQ(4, 4);
            EXPECT_EQ(5, 5);
            EXPECT_EQ(6, 6);
            EXPECT_EQ(7, 7);
            EXPECT_EQ(8, 8);
            EXPECT_EQ(9, 9);
            EXPECT_EQ(10, 10);
        });

    for (std::thread& t : threads)
        t.join();
}
 
int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Parallel Test 1" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    auto result = runner->runTests();
    if (result != EXIT_SUCCESS)
    {
        std::cout << "[ FAILED ] Some validations failed" << std::endl;
        return EXIT_FAILURE;
    }

    auto tr = runner->getTestResults();

    if (tr.passedVerifications == 500)
    {
        return EXIT_SUCCESS;
    }

    std::cerr << "[ FAILED ] Expected 500 validations to pass" << std::endl;

    return EXIT_FAILURE;
}