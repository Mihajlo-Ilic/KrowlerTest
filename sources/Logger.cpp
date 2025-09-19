// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/Logger.hpp"

#include <iostream>
#include <cstring>

using namespace ktest::hidden;

Logger* Logger::_instance = nullptr;

Logger* Logger::getInstance()
{
    if (_instance == nullptr)
    {
        _instance = new Logger();
    }
    return _instance;
}

void Logger::setLogLevel(LogLevel level)
{
    _logLevel = level;
}

void Logger::setSharedMemory(SharedMemory* sharedMemory)
{
    _sharedMemory = sharedMemory;
}

void Logger::setRunnerIndex(size_t index)
{
    runnerIndex = index;
}

void Logger::setUnorderedLogging(bool unordered)
{
    isUnorderedLogging = unordered;
}

void Logger::incrementErrors()
{
    _sharedMemory->numFailedVerifications[runnerIndex]++;
}

void Logger::incrementPasses()
{
    _sharedMemory->numPassedVerifications[runnerIndex]++;
}

void Logger::pushTestEnd()
{
    if (isUnorderedLogging)
    {
        return;
    }

    if (runnerIndex != -1)
    {
        while (_sharedMemory->runnerLogs[runnerIndex][queueIndex].hasData)
        {
            // Wait until the log queue entry is available
        }
        
        _sharedMemory->runnerLogs[runnerIndex][queueIndex].testEndFlag = true;
        _sharedMemory->runnerLogs[runnerIndex][queueIndex].hasData = true;
        queueIndex = (queueIndex + 1) % 10;
    }
}

void Logger::log(char message[MESSAGE_MAX_SIZE], Tag tag)
{
    if (isUnorderedLogging)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        if (tag == FAILED_VERIFICATION) incrementErrors();
        if (tag == PASSED_VERIFICATION) incrementPasses();

        if (_logLevel == SILENT && (tag != ERROR || tag != FAILED || tag != FAILED_VERIFICATION))
            return;

        if (_logLevel == STANDARD && (tag == PASSED_VERIFICATION))
            return;
        
        std::cout << logColorTag(tag) << message << std::endl;
        return;
    }

    if (runnerIndex != -1)
    {
        std::lock_guard<std::mutex> lock(_mutex);

        if (tag == FAILED_VERIFICATION) incrementErrors();
        if (tag == PASSED_VERIFICATION) incrementPasses();

        if (_logLevel == SILENT && (tag != ERROR || tag != FAILED || tag != FAILED_VERIFICATION))
            return;

        if (_logLevel == STANDARD && (tag == PASSED_VERIFICATION))
            return;

        int i = 0;
        while (_sharedMemory->runnerLogs[runnerIndex][queueIndex].hasData)
        {
        }

        strncpy(_sharedMemory->runnerLogs[runnerIndex][queueIndex].message, message, sizeof(_sharedMemory->runnerLogs[runnerIndex][queueIndex].message));
        _sharedMemory->runnerLogs[runnerIndex][queueIndex].hasData = true;
        _sharedMemory->runnerLogs[runnerIndex][queueIndex].messageTag = static_cast<unsigned>(tag);
        queueIndex = (queueIndex + 1) % 10;
    }
    else
    {
        std::cout << logColorTag(tag) << message << std::endl;
    }
}

const char* Logger::logColorTag(Tag tag)
{
    switch (tag)
    {
        case Logger::INFO:
            return "[\033[36m INFO    \033[0m] ";
        case Logger::FAILED:
            return "[\033[31m FAILED  \033[0m] ";
        case Logger::PASSED:
            return "[\033[32m PASSED  \033[0m] ";
        case Logger::STARTED:
            return "[\033[37m STARTED \033[0m] ";
        case Logger::ERROR:
            return "[\033[31m ERROR   \033[0m] ";
        case Logger::TIMEOUT:
            return "  - \033[33mTimeout \033[0m ";
        case Logger::FAILED_VERIFICATION:
            return "  - \033[31mFailed  \033[0m ";
        case Logger::PASSED_VERIFICATION:
            return "  - \033[32mVerified  \033[0m ";
        default:
            return "";
    }

    return "";
}

template <>
void ktest::hidden::logValue<std::string>(char buffer[MESSAGE_MAX_SIZE], const std::string& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%s", value.c_str());
}

template <>
void ktest::hidden::logValue<short>(char buffer[MESSAGE_MAX_SIZE], const short& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%hd", value);
}

template <>
void ktest::hidden::logValue<int>(char buffer[MESSAGE_MAX_SIZE], const int& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%d", value);
}

template <>
void ktest::hidden::logValue<long int>(char buffer[MESSAGE_MAX_SIZE], const long int& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%ld", value);
}

template <>
void ktest::hidden::logValue<long long int>(char buffer[MESSAGE_MAX_SIZE], const long long int& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%lld", value);
}

template <>
void ktest::hidden::logValue<float>(char buffer[MESSAGE_MAX_SIZE], const float& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%f", value);
}

template <>
void ktest::hidden::logValue<char>(char buffer[MESSAGE_MAX_SIZE], const char& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%c", value);
}

template <>
void ktest::hidden::logValue<double>(char buffer[MESSAGE_MAX_SIZE], const double& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%lf", value);
}

template <>
void ktest::hidden::logValue<short unsigned>(char buffer[MESSAGE_MAX_SIZE], const short unsigned& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%hu", value);
}

template <>
void ktest::hidden::logValue<unsigned>(char buffer[MESSAGE_MAX_SIZE], const unsigned& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%u", value);
}

template <>
void ktest::hidden::logValue<long unsigned>(char buffer[MESSAGE_MAX_SIZE], const long unsigned& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%lu", value);
}

template <>
void ktest::hidden::logValue<long long unsigned>(char buffer[MESSAGE_MAX_SIZE], const long long unsigned& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%llu", value);
}

template <>
void ktest::hidden::logValue<bool>(char buffer[MESSAGE_MAX_SIZE], const bool& value)
{
    snprintf(buffer, MESSAGE_MAX_SIZE, "%s", value ? "true" : "false");
}