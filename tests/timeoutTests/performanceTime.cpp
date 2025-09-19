// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>
#include <thread>

TEST(FIRST_TEST)
{
    EXPECT_TIME_LE(SECONDS(2), std::this_thread::sleep_for(std::chrono::seconds(3)));
}

TEST(SECOND_TEST)
{
    EXPECT_TIME_GE(SECONDS(2) + MILLISECONDS(500), std::this_thread::sleep_for(std::chrono::seconds(3)));
}

TEST(THIRD_TEST)
{
    EXPECT_AVG_TIME_LE(SECONDS(1) + MILLISECONDS(500), 5, std::this_thread::sleep_for(std::chrono::seconds(1)));
}

int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Performance Timeout Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    return runner->runTests();
}