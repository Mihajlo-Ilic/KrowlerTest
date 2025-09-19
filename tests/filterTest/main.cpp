// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

TEST(FIRST_1TEST)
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
    std::cout << "[ STARTED ] Filter Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    auto tests = runner->getTests();

    if (tests.size() != 1)
    {
        std::cerr << "[ FAILED ] Wrong number of registered tests Expected: " << 1 << " Got: " << tests.size() << std::endl;
        return EXIT_FAILURE;
    }

    if (strcmp(tests[0]->getName(), "FIRST_1TEST") != 0)
    {
        std::cerr << "[ FAILED ]  Bad order of tests first test name: " << tests[0]->getName() << " expected: FIRST_1TEST" << std::endl;
        return EXIT_FAILURE;
    }
    
    std::cout << "[ PASSED ] Tests filtered succesfully" << std::endl;
    return 0;
}