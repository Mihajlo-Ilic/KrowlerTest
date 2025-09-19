// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

TEST(SECOND_TEST)
{
}

int main()
{
    std::cout << "[ STARTED ] Registration Test" << std::endl;
    const int EXPECTED_NUMBER_OF_TESTS = 3;

    auto runner = ktest::hidden::TestRunner::getInstance();
    auto tests = runner->getTests();

    if (tests.size() != EXPECTED_NUMBER_OF_TESTS)
    {
        std::cerr << "[ FAILED ] Wrong number of registered tests Expected: " << EXPECTED_NUMBER_OF_TESTS << " Got: " << tests.size() << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[0]->getName(), "FIRST_TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[0]->getName() << " expected: FIRST_TEST" << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[1]->getName(), "THIRD_TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[1]->getName() << " expected: THIRD_TEST" << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[2]->getName(), "SECOND_TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[2]->getName() << " expected: SECOND_TEST" << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "[ PASSED ] All tests succesfully registered" << std::endl; 
    return EXIT_SUCCESS;
}