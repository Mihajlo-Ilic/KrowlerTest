// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/Test.hpp"

#include <cstdlib>
#include <iostream>
#include <random>
#include <regex>
#include <algorithm>

void ktest::Test::setUp()
{

}

void ktest::Test::cleanUp()
{

}

ktest::hidden::TestRunner* ktest::hidden::TestRunner::_instance = nullptr;

ktest::hidden::TestRunner* ktest::hidden::TestRunner::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new TestRunner();
    }
    return _instance;
}

const std::vector<ktest::Test*>& ktest::hidden::TestRunner::getTests()
{
    return _tests; 
}

void ktest::hidden::TestRunner::parseCmdArguments(int argc, char** argv)
{
    _cmdParser.parse(argc, argv);

    if (!_cmdParser.filter().empty())
    {
        std::regex filterRegex(_cmdParser.filter());

        auto it = std::remove_if(_tests.begin(), _tests.end(),
            [this, &filterRegex](Test* test) { return !std::regex_search(test->getName(), filterRegex); });

        _tests.erase(it, _tests.end());
    }

    if (_cmdParser.hasShuffle())
    {
        std::cout << "Shuffling tests with seed: " << _cmdParser.shuffleSeed() << std::endl;

        shuffleTests(_cmdParser.shuffleSeed());
    }

    if (!_cmdParser.logLevel().empty())
    {
        if (_cmdParser.logLevel() == "silent")
        {
            Logger::getInstance()->setLogLevel(Logger::SILENT);
        }
        else if (_cmdParser.logLevel() == "verbose")
        {
            Logger::getInstance()->setLogLevel(Logger::VERBOSE);
        }
        else if (_cmdParser.logLevel() == "standard")
        {
            Logger::getInstance()->setLogLevel(Logger::STANDARD);
        }

    }
    else
    {
        Logger::getInstance()->setLogLevel(Logger::STANDARD);
    }
}

void ktest::hidden::TestRunner::addTest(Test* test)
{
    _tests.push_back(test);
}

bool ktest::hidden::TestRunner::registerTest(Test* test)
{
    TestRunner::getInstance()->addTest(test);

    return true;
}

void ktest::hidden::TestRunner::shuffleTests(unsigned seed)
{
    auto rng = std::mt19937{seed};
    std::shuffle(_tests.begin(), _tests.end(), rng);
}

int ktest::hidden::TestRunner::runTests()
{
    runTestsImplementation();

    std::cout << std::endl;
    std::cout << "====== Test Results ======" << std::endl;
    std::cout << "Total Tests : " << _tests.size() << std::endl;
    std::cout << "Passed Tests: " << _results.passedTests << std::endl;
    std::cout << "Failed Tests: " << _results.failedTests << std::endl;
    std::cout << "Failed Verifications: " << _results.failedVerifications << std::endl;
    std::cout << "Passed Verifications: " << _results.passedVerifications << std::endl;
    std::cout << std::endl;

    if (_results.failedVerifications > 0 || _results.failedTests > 0)
    {
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

ktest::hidden::TestRunner::TestResults ktest::hidden::TestRunner::getTestResults() const
{
    return _results;
}