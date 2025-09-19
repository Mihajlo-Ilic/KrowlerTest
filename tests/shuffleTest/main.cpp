// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

TEST(FIRST_TEST)
{

}

TEST(SECOND_TEST)
{

}

TEST(THIRD_TEST)
{

}

int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Shuffle Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    auto tests = runner->getTests();

    if (tests.size() != 3)
    {
        std::cerr << "[ FAILED ] Wrong number of registered tests Expected: " << 3 << " Got: " << tests.size() << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[0]->getName(), "FIRST_TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[0]->getName() << " expected: FIRST_TEST" << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[1]->getName(), "SECOND_TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[1]->getName() << " expected: SECOND_TEST" << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[2]->getName(), "THIRD_TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[2]->getName() << " expected: THIRD_TEST" << std::endl;
        return EXIT_FAILURE;
    }
    
    std::cout << "[ PASSED ] Tests shuffled randomly" << std::endl;
    return 0;
}