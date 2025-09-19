// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/Test.hpp"
#include "../includes/KTestDefines.hpp"

#include <cstdlib>
#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <signal.h>
#include <string.h>

#include <vector>

using namespace ktest::hidden;

void TestRunner::initializeSharedMemory()
{
    _sharedMemory = (SharedMemory*) mmap(nullptr, sizeof(SharedMemory), 
                            PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (_sharedMemory == MAP_FAILED)
    {
        std::cerr << "[ ERROR ] Failed to allocate shared memory." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
    {
        _sharedMemory->currentTest[i] = 0;
        _sharedMemory->numFailedVerifications[i] = 0;
        _sharedMemory->numPassedVerifications[i] = 0;
        _sharedMemory->numFailedTests[i] = 0;
        _sharedMemory->numPassedTests[i] = 0;
        _sharedMemory->testStarted[i] = 0;
        _sharedMemory->timeTestStarted[i] = NANOSECONDS(0);

        for (size_t j = 0; j < 10; ++j)
        {
            _sharedMemory->runnerLogs[i][j].hasData = false;
        }
    }
}

void TestRunner::runTestsImplementation()
{
    initializeSharedMemory();

    auto logger = Logger::getInstance();
    logger->setSharedMemory(_sharedMemory);

    RunnerData data;

    initializeRunnerData(data);

    while (data.runnersFinishedSuccessfully < _cmdParser.numRunners())
    {

        if (data.runnersActive < (_cmdParser.numRunners() - data.runnersFinishedSuccessfully))
        {
            size_t runnerIndex = 0;

            for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
            {
                if (data.runnerPids[i] == -1)
                {
                    runnerIndex = i;
                    break;
                }
            }

            // Create a child runner process
            startNewRunner(data, runnerIndex);
        }
        else
        {
            for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
            {
                if (data.runnerPids[i] < 0)
                    continue;

                handleRunnerLogs(data, i);

                int status;
                int result = waitpid(data.runnerPids[i], &status, WNOHANG);

                if (result != 0)
                {
                    data.runnerRanges[i].first = _sharedMemory->currentTest[i] + 1; // Move to the next test for this runner
                    data.queueIndex[i] = 0;

                    if (WIFEXITED(status))
                    {
                        handleRunnerFinishedSuccessfully(data, i);
                    }
                    else
                    {
                        handleRunnerCrashed(data, i, status);
                    }
                }
                else
                {
                    checkRunnerTimeout(data, i);
                }
            }
        }
    }

    closeSharedMemory();
}

void TestRunner::closeSharedMemory()
{
    for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
    {
        _results.passedTests += _sharedMemory->numPassedTests[i];
        _results.failedTests += _sharedMemory->numFailedTests[i];
        _results.failedVerifications += _sharedMemory->numFailedVerifications[i];
        _results.passedVerifications += _sharedMemory->numPassedVerifications[i];
    }

    if (_sharedMemory)
    {
        munmap(_sharedMemory, sizeof(SharedMemory));
        _sharedMemory = nullptr;
    }
}

void TestRunner::initializeRunnerData(RunnerData& data)
{
    data.runnersFinishedSuccessfully = 0;
    data.runnersActive = 0;

    const size_t testsPerRunner = (_tests.size() + _cmdParser.numRunners() - 1) / _cmdParser.numRunners();

    for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
    {
        data.runnerPids[i] = -1;
        data.runnerRanges[i] = {i * testsPerRunner, i * testsPerRunner + testsPerRunner};

        if (i == _cmdParser.numRunners() - 1)
        {
            // Last runner takes the remaining tests
            data.runnerRanges[i].second = _tests.size();
        }

        data.queueIndex[i] = 0;

        data.logBuffers[i].reserve(RUNNER_LOG_BUFFER_INITIAL_SIZE); // Reserve some space for log messages
    }
}

void TestRunner::startNewRunner(RunnerData& data, size_t runnerIndex)
{
    int pid = fork();
    if (pid < 0)
    {
        std::cerr << "[ ERROR    ] Fork failed for runner." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    if (pid == 0) // Child process
    {
        auto logger = Logger::getInstance();
        
        sprintf(data.messageBuffer, "Started a runner %d", getpid());
        logger->log(data.messageBuffer, Logger::INFO);

        logger->setRunnerIndex(runnerIndex);
        logger->setUnorderedLogging(_cmdParser.isUnorderedLogging());

        size_t startIndex = data.runnerRanges[runnerIndex].first;
        size_t endIndex = data.runnerRanges[runnerIndex].second;

        for (size_t i = startIndex; i < endIndex; ++i)
        {
            _sharedMemory->currentTest[runnerIndex] = i;
            
            const size_t numberOfFailedVerifications = _sharedMemory->numFailedVerifications[runnerIndex];

            _sharedMemory->timeTestStarted[runnerIndex] = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch());
            _sharedMemory->testStarted[runnerIndex] = 1;

            sprintf(data.messageBuffer, "%s", _tests[i]->getName());
            logger->log(data.messageBuffer, Logger::STARTED);

            _tests[i]->setUp();
            _tests[i]->run();
            _sharedMemory->testStarted[runnerIndex] = 0;

            if (_sharedMemory->numFailedVerifications[runnerIndex] > numberOfFailedVerifications)
            {
                sprintf(data.messageBuffer, "%s", _tests[i]->getName());
                logger->log(data.messageBuffer, Logger::FAILED);
                _sharedMemory->numFailedTests[runnerIndex]++;
            }
            else
            {
                sprintf(data.messageBuffer, "%s", _tests[i]->getName());
                logger->log(data.messageBuffer, Logger::PASSED);
                _sharedMemory->numPassedTests[runnerIndex]++;
            }
            logger->pushTestEnd();

            _tests[i]->cleanUp();
        }

        std::exit(EXIT_SUCCESS);
    }
    else // Parent process
    {
        data.runnersActive++;
        data.runnerPids[runnerIndex] = pid;
    }
}

void TestRunner::runnerProcess()
{
    // This function is no longer used in the refactored code.
    // The runner logic has been integrated into runTestsImplementation().
}

void TestRunner::handleRunnerLogs(RunnerData& data, size_t runnerIndex)
{
    if (_sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].hasData && !_cmdParser.isUnorderedLogging())
    {
        // Process the log entry
        if (_sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].testEndFlag)
        {
            _sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].testEndFlag = false;

            flushLogs(data, runnerIndex);
        }
        else
        {
            data.logBuffers[runnerIndex] += std::string(Logger::logColorTag((Logger::Tag)_sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].messageTag));
            data.logBuffers[runnerIndex] += std::string(_sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].message) + "\n";
        }

        _sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].hasData = false;
        data.queueIndex[runnerIndex] = (data.queueIndex[runnerIndex] + 1) % 10; // Move to the next log entry
    }
}

void TestRunner::flushLogs(RunnerData& data, size_t runnerIndex)
{
    std::cout << data.logBuffers[runnerIndex];
    data.logBuffers[runnerIndex].clear();
}

void TestRunner::handleRunnerFinishedSuccessfully(RunnerData& data, size_t runnerIndex)
{
    auto logger = Logger::getInstance();
    sprintf(data.messageBuffer, "Runner %d finished", data.runnerPids[runnerIndex]);
    logger->log(data.messageBuffer, Logger::INFO);
    
    data.runnersActive--;
    data.runnersFinishedSuccessfully++;
    data.runnerPids[runnerIndex] = -2;

    flushLogs(data, runnerIndex);
}

void TestRunner::handleRunnerCrashed(RunnerData& data, size_t runnerIndex, int exitCode)
{
    flushLogs(data, runnerIndex);

    auto logger = Logger::getInstance();

    sprintf(data.messageBuffer, "Runner %d crashed: %d %s", data.runnerPids[runnerIndex], exitCode, strsignal(WTERMSIG(exitCode)));
    logger->log(data.messageBuffer, Logger::ERROR);
    
    data.runnersActive--;
    _sharedMemory->numFailedTests[runnerIndex]++;
    data.runnerPids[runnerIndex] = -1;
}

void TestRunner::checkRunnerTimeout(RunnerData& data, size_t runnerIndex)
{
    if (_sharedMemory->testStarted[runnerIndex] == 1)
    {
        auto elapsedTime = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()) - _sharedMemory->timeTestStarted[runnerIndex];

        if (elapsedTime > _tests[_sharedMemory->currentTest[runnerIndex]]->_timeOut)
        {
            kill(data.runnerPids[runnerIndex], SIGKILL);

            flushLogs(data, runnerIndex);

            auto logger = Logger::getInstance();

            sprintf(data.messageBuffer, "Test %s Timeout Exceeded %s", _tests[_sharedMemory->currentTest[runnerIndex]]->getName(), timeToString(elapsedTime).c_str());

            logger->log(data.messageBuffer, Logger::TIMEOUT);

            _sharedMemory->testStarted[runnerIndex] = 0;
            _sharedMemory->timeTestStarted[runnerIndex] = NANOSECONDS(0);
        }
    }
}
