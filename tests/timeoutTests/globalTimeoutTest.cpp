// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>
#include <thread>

TEST(FIRST_TEST)
{
    std::this_thread::sleep_for(std::chrono::seconds(11));
}

TEST(SECOND_TEST)
{

}

int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Global Timeout Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    return runner->runTests();
}