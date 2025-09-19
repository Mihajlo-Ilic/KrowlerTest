// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>
#include <thread>

TEST_T(FIRST_TEST, std::chrono::seconds(4))
{
    std::this_thread::sleep_for(std::chrono::seconds(2));
}

TEST_T(SECOND_TEST, std::chrono::seconds(3))
{
    std::this_thread::sleep_for(std::chrono::seconds(4));
}

int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Global Timeout Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    return runner->runTests();
}