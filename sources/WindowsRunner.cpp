// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/Test.hpp"

#include <cstdlib>
#include <iostream>
#include <windows.h>
#include <stdio.h>
#include <conio.h>
#include <tchar.h>

using namespace ktest::hidden;

void TestRunner::runTestsImplementation()
{
    initializeSharedMemory();

    auto logger = Logger::getInstance();
    logger->setSharedMemory(_sharedMemory);

    if (_cmdParser.isRunner()) // If this is a runner process, execute the tests
    {
        runnerProcess();
    } // Parent process, starts and handles new runners
    else
    {
        RunnerData data;

        initializeRunnerData(data);

        while (data.runnersFinishedSuccessfully < _cmdParser.numRunners())
        {

            const bool canStartNewRunner = data.runnersActive < (_cmdParser.numRunners() - data.runnersFinishedSuccessfully);

            if (canStartNewRunner) // If we can start a new runner, do it
            {
                size_t runnerIndex = 0;

                // Find which runner index is free
                for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
                {
                    if (data.finishedRunners[i] == false && data.runnerPids[i] == NULL)
                    {
                        runnerIndex = i;
                        break;
                    }
                }

                startNewRunner(data, runnerIndex);
            }
            else // Otherwise, check the status of existing runners
            {
                for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
                {
                    if (data.runnerPids[i] == NULL)
                        continue;

                    handleRunnerLogs(data, i); // Collect and process logs from the runner

                    DWORD exitCode;
                    GetExitCodeProcess(data.runnerPids[i], &exitCode);

                    if (exitCode != STILL_ACTIVE)
                    {
                        data.queueIndex[i] = 0;

                        if (exitCode == 0)
                        {
                            handleRunnerFinishedSuccessfully(data, i);
                        }
                        else
                        {
                            handleRunnerCrashed(data, i, exitCode);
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
}

void TestRunner::initializeSharedMemory()
{
    HANDLE hMapFile;

    hMapFile = CreateFileMapping(
        INVALID_HANDLE_VALUE,       // use paging file
        NULL,                       // default security
        PAGE_READWRITE,             // read/write access
        0,                          // maximum object size (high-order DWORD)
        sizeof(SharedMemory),       // maximum object size (low-order DWORD)
        TEXT("KTestSharedMemory")); // name of mapping object

    if (hMapFile == NULL)
    {
        std::cerr << "[ ERROR ] Could not create file mapping object: " << GetLastError() << std::endl;
        std::exit(EXIT_FAILURE);
    }

    _sharedMemory = (SharedMemory *)MapViewOfFile(hMapFile,            // handle to map object
                                                  FILE_MAP_ALL_ACCESS, // read/write permission
                                                  0,
                                                  0,
                                                  sizeof(SharedMemory));

    if (_sharedMemory == NULL)
    {
        std::cerr << "[ ERROR ] Could not map view of file: " << GetLastError() << std::endl;
        CloseHandle(hMapFile);
        std::exit(EXIT_FAILURE);
    }

    if (_cmdParser.isRunner())
    {
        // Runner processes should not reinitialize the shared memory
        return;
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
        UnmapViewOfFile(_sharedMemory);
        _sharedMemory = nullptr;
    }
}

void TestRunner::initializeRunnerData(RunnerData &data)
{
    data.runnersFinishedSuccessfully = 0;
    data.runnersActive = 0;

    const size_t testsPerRunner = (_tests.size() + _cmdParser.numRunners() - 1) / _cmdParser.numRunners();

    for (size_t i = 0; i < _cmdParser.numRunners(); ++i)
    {
        data.runnerPids[i] = NULL;
        data.runnerRanges[i] = {i * testsPerRunner, i * testsPerRunner + testsPerRunner};

        _sharedMemory->currentTest[i] = data.runnerRanges[i].first;

        data.finishedRunners[i] = false;

        if (i == _cmdParser.numRunners() - 1)
        {
            // Last runner takes the remaining tests
            data.runnerRanges[i].second = _tests.size();
        }

        data.queueIndex[i] = 0;

        data.logBuffers[i].reserve(RUNNER_LOG_BUFFER_INITIAL_SIZE); // Reserve some space for log messages
    }
}

void TestRunner::startNewRunner(RunnerData &data, size_t runnerIndex)
{
    auto processArgs = GetCommandLine();
    std::string runnerArg = std::string(processArgs) + " --runner " + std::to_string(runnerIndex) + " " + std::to_string(data.runnerRanges[runnerIndex].second);
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    if (!CreateProcess(NULL,                                  // No module name (use command line)
                       const_cast<char *>(runnerArg.c_str()), // Command line
                       NULL,                                  // Process handle not inheritable
                       NULL,                                  // Thread handle not inheritable
                       FALSE,                                 // Set handle inheritance to FALSE
                       0,                                     // No creation flags
                       NULL,                                  // Use parent's environment block
                       NULL,                                  // Use parent's starting directory
                       &si,                                   // Pointer to STARTUPINFO structure
                       &pi)                                   // Pointer to PROCESS_INFORMATION structure
    )
    {
        std::cerr << "[ ERROR    ] CreateProcess failed (" << GetLastError() << ")." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    data.runnersActive++;
    data.runnerPids[runnerIndex] = pi.hProcess;
}

void TestRunner::runnerProcess()
{
    char messageBuffer[MESSAGE_MAX_SIZE];
    unsigned runnerIndex = _cmdParser.runnerIndex();

    auto logger = Logger::getInstance();

    sprintf(messageBuffer, "Started a runner %d", getpid());
    logger->log(messageBuffer, Logger::INFO);

    logger->setRunnerIndex(runnerIndex);
    logger->setUnorderedLogging(_cmdParser.isUnorderedLogging());

    size_t startIndex = _sharedMemory->currentTest[runnerIndex];
    size_t endIndex = _cmdParser.runnerLastTest();

    for (size_t i = startIndex; i < endIndex; ++i)
    {
        _sharedMemory->currentTest[runnerIndex] = i;

        const size_t numberOfFailedVerifications = _sharedMemory->numFailedVerifications[runnerIndex];

        _sharedMemory->timeTestStarted[runnerIndex] = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch());
        _sharedMemory->testStarted[runnerIndex] = 1;

        sprintf(messageBuffer, "%s", _tests[i]->getName());
        logger->log(messageBuffer, Logger::STARTED);

        _tests[i]->setUp();
        _tests[i]->run();
        _sharedMemory->testStarted[runnerIndex] = 0;

        if (_sharedMemory->numFailedVerifications[runnerIndex] > numberOfFailedVerifications)
        {
            sprintf(messageBuffer, "%s", _tests[i]->getName());
            logger->log(messageBuffer, Logger::FAILED);

            _sharedMemory->numFailedTests[runnerIndex]++;
        }
        else
        {
            sprintf(messageBuffer, "%s", _tests[i]->getName());
            logger->log(messageBuffer, Logger::PASSED);

            _sharedMemory->numPassedTests[runnerIndex]++;
        }
        logger->pushTestEnd();

        _tests[i]->cleanUp();
    }

    std::exit(0);
}

void TestRunner::handleRunnerLogs(RunnerData &data, size_t runnerIndex)
{
    if (_sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].hasData && !_cmdParser.isUnorderedLogging())
    {
        // Process the log entry
        if (_sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].testEndFlag)
        {
            _sharedMemory->runnerLogs[runnerIndex][data.queueIndex[runnerIndex]].testEndFlag = false;

            std::cout << data.logBuffers[runnerIndex];
            data.logBuffers[runnerIndex].clear();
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

void TestRunner::flushLogs(RunnerData &data, size_t runnerIndex)
{
    std::cout << data.logBuffers[runnerIndex];
    data.logBuffers[runnerIndex].clear();
}

void TestRunner::handleRunnerFinishedSuccessfully(RunnerData &data, size_t runnerIndex)
{
    flushLogs(data, runnerIndex);

    auto logger = Logger::getInstance();

    sprintf(data.messageBuffer, "Runner %llu finished", runnerIndex);
    logger->log(data.messageBuffer, Logger::INFO);

    data.runnersActive--;
    data.runnersFinishedSuccessfully++;
    data.finishedRunners[runnerIndex] = true;
    data.runnerPids[runnerIndex] = NULL;
}

void TestRunner::handleRunnerCrashed(RunnerData &data, size_t runnerIndex, int exitCode)
{
    flushLogs(data, runnerIndex);

    auto logger = Logger::getInstance();
    sprintf(data.messageBuffer, "Runner %llu crashed: %d", runnerIndex, exitCode);

#undef ERROR
    logger->log(data.messageBuffer, ktest::hidden::Logger::Tag::ERROR);
#define ERROR 0

    data.runnersActive--;
    _sharedMemory->numFailedTests[runnerIndex]++;
    data.runnerPids[runnerIndex] = NULL;
    _sharedMemory->currentTest[runnerIndex]++;
}

void TestRunner::checkRunnerTimeout(RunnerData &data, size_t runnerIndex)
{
    if (_sharedMemory->testStarted[runnerIndex] == 1)
    {
        auto elapsedTime = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()) - _sharedMemory->timeTestStarted[runnerIndex];

        if (elapsedTime > _tests[_sharedMemory->currentTest[runnerIndex]]->_timeOut)
        {
            TerminateProcess(data.runnerPids[runnerIndex], 1);

            flushLogs(data, runnerIndex);

            auto logger = Logger::getInstance();
            sprintf(data.messageBuffer, "Test %s Timeout Exceeded %s", _tests[_sharedMemory->currentTest[runnerIndex]]->getName(), timeToString(elapsedTime).c_str());

            logger->log(data.messageBuffer, Logger::TIMEOUT);

            _sharedMemory->testStarted[runnerIndex] = 0;
            _sharedMemory->timeTestStarted[runnerIndex] = NANOSECONDS(0);
        }
    }
}