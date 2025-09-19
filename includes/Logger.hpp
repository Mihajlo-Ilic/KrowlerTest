// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>
#include <chrono>
#include <mutex>
#include <type_traits>
#include <sstream>

#include "KTestDefines.hpp"

namespace ktest
{   

    namespace hidden
    {
        struct log_queue_entry
        {
            bool hasData = false;
            bool testEndFlag = false;
            char message[MESSAGE_MAX_SIZE];
            unsigned messageTag;
        };

        struct SharedMemory
        {
            size_t currentTest[KTEST_MAX_RUNNERS];
            size_t numFailedVerifications[KTEST_MAX_RUNNERS];
            size_t numPassedVerifications[KTEST_MAX_RUNNERS];
            size_t numFailedTests[KTEST_MAX_RUNNERS];
            size_t numPassedTests[KTEST_MAX_RUNNERS];
            bool testStarted[KTEST_MAX_RUNNERS];
            std::chrono::nanoseconds timeTestStarted[KTEST_MAX_RUNNERS];
            log_queue_entry runnerLogs[KTEST_MAX_RUNNERS][10];
        };

        class Logger
        {
            public:
                enum LogLevel
                {
                    SILENT   = 0, // No output
                    STANDARD = 1, // Standard output
                    VERBOSE  = 2  // Detailed output
                };

                enum Tag
                {
                    INFO = 0,
                    FAILED = 1,
                    PASSED = 2,
                    STARTED = 3,
                    ERROR = 4,
                    TIMEOUT = 5,
                    FAILED_VERIFICATION = 6,
                    PASSED_VERIFICATION = 7
                };

                static Logger* getInstance();

                void setLogLevel(LogLevel level);

                void setSharedMemory(SharedMemory* sharedMemory);
                void setRunnerIndex(size_t index);
                void setUnorderedLogging(bool unordered);

                void incrementErrors();
                void incrementPasses();

                void pushTestEnd();

                void log(char message[MESSAGE_MAX_SIZE], Tag tag = INFO);

                static const char* logColorTag(Tag tag);

            private:
                Logger() = default;

                static Logger* _instance;

                std::mutex _mutex;

                LogLevel _logLevel = STANDARD;

                SharedMemory* _sharedMemory = nullptr;
                size_t runnerIndex = -1;
                size_t queueIndex = 0;
                bool isUnorderedLogging;
        };

        template <typename T, typename = std::void_t<>>
        struct has_ostream_operator_impl : std::false_type {};

        template <typename T>
        struct has_ostream_operator_impl<T, std::void_t<decltype(std::declval<std::ostream&>() << std::declval<const T&>())>>
            : std::true_type {};

        template <typename T>
        constexpr bool has_ostream_operator_v = has_ostream_operator_impl<T>::value;

        template <typename T>
        typename std::enable_if<has_ostream_operator_v<T>, void>::type
        logValue(char buffer[MESSAGE_MAX_SIZE], const T& value) 
        {
            std::stringstream ss;
            ss << value;
            snprintf(buffer, MESSAGE_MAX_SIZE, "%s", ss.str().c_str());
        }

        template <typename T>
        typename std::enable_if<!has_ostream_operator_v<T>, void>::type
        logValue(char buffer[MESSAGE_MAX_SIZE], const T& value) 
        {
            snprintf(buffer, MESSAGE_MAX_SIZE, "%p", &value);
        }

        template <>
        void logValue<std::string>(char buffer[MESSAGE_MAX_SIZE], const std::string& value);


        template <>
        void logValue<short>(char buffer[MESSAGE_MAX_SIZE], const short& value);

        template <>
        void logValue<int>(char buffer[MESSAGE_MAX_SIZE], const int& value);

        template <>
        void logValue<long int>(char buffer[MESSAGE_MAX_SIZE], const long int& value);

        template <>
        void logValue<long long int>(char buffer[MESSAGE_MAX_SIZE], const long long int& value);

        template <>
        void logValue<float>(char buffer[MESSAGE_MAX_SIZE], const float& value);

        template <>
        void logValue<double>(char buffer[MESSAGE_MAX_SIZE], const double& value);

        template <>
        void logValue<char>(char buffer[MESSAGE_MAX_SIZE], const char& value);

        template <>
        void logValue<unsigned short>(char buffer[MESSAGE_MAX_SIZE], const unsigned short& value);

        template <>
        void logValue<unsigned>(char buffer[MESSAGE_MAX_SIZE], const unsigned& value);

        template <>
        void logValue<unsigned long>(char buffer[MESSAGE_MAX_SIZE], const unsigned long& value);

        template <>
        void logValue<unsigned long long>(char buffer[MESSAGE_MAX_SIZE], const unsigned long long& value);

        template <>
        void logValue<bool>(char buffer[MESSAGE_MAX_SIZE], const bool& value);
        
    }
}

#endif