// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#ifndef TEST_HPP
#define TEST_HPP

#include "CmdParser.hpp"
#include "Logger.hpp"
#include "Validators.hpp"
#include "TimeMeasureDefines.hpp"

#include <vector>
#include <string>
#include <array>

namespace ktest
{

    namespace hidden
    {
        class TestRunner;
    }

    class Test
    {
    public:
        Test() = default;
        Test(std::chrono::nanoseconds timeOut) : _timeOut(timeOut) {}
        virtual const char *getName() = 0;

        virtual void setUp();
        virtual void cleanUp();

        virtual void run() = 0;

    private:
        std::chrono::nanoseconds _timeOut = NANOSECONDS(10000000000); // 10 seconds

        friend class hidden::TestRunner;
    };

    namespace hidden
    {

        class TestRunner
        {
        public:
            static TestRunner *getInstance();

            struct RunnerData
            {
                std::array<PROCESS_HANDLE, KTEST_MAX_RUNNERS> runnerPids;
                std::array<test_range, KTEST_MAX_RUNNERS> runnerRanges;
                std::array<std::string, KTEST_MAX_RUNNERS> logBuffers;
                std::array<size_t, KTEST_MAX_RUNNERS> queueIndex;
                std::array<bool, KTEST_MAX_RUNNERS> finishedRunners;

                size_t runnersFinishedSuccessfully;
                size_t runnersActive;

                char messageBuffer[MESSAGE_MAX_SIZE];
            };

            struct TestResults
            {
                size_t passedTests;
                size_t failedTests;
                size_t passedVerifications;
                size_t failedVerifications;
            };

            static bool registerTest(Test *test);

            void addTest(Test *test);

            void parseCmdArguments(int argc, char **argv);

            int runTests();

            void shuffleTests(unsigned seed);

            const std::vector<Test *> &getTests();

            TestResults getTestResults() const;

        private:
            TestRunner() = default;

            void runTestsImplementation();

            void initializeSharedMemory();

            void closeSharedMemory();

            void initializeRunnerData(RunnerData &data);

            void startNewRunner(RunnerData &data, size_t runnerIndex);

            void runnerProcess();

            void handleRunnerLogs(RunnerData &data, size_t runnerIndex);

            void flushLogs(RunnerData &data, size_t runnerIndex);

            void handleRunnerFinishedSuccessfully(RunnerData &data, size_t runnerIndex);

            void handleRunnerCrashed(RunnerData &data, size_t runnerIndex, int exitCode);

            void checkRunnerTimeout(RunnerData &data, size_t runnerIndex);

            static TestRunner *_instance;

            CmdParser _cmdParser;
            std::vector<Test *> _tests;
            std::chrono::nanoseconds _timeOut = NANOSECONDS(10000000000); // 10 seconds

            SharedMemory *_sharedMemory = nullptr;

            TestResults _results = {0, 0, 0, 0};
        };

    }

#define TEST(NAME)                                                                      \
    class NAME : public ktest::Test                                                     \
    {                                                                                   \
    public:                                                                             \
        virtual const char *getName() override { return #NAME; }                        \
        virtual void run() override;                                                    \
                                                                                        \
    private:                                                                            \
        static const bool _registered;                                                  \
    };                                                                                  \
    const bool NAME::_registered = ktest::hidden::TestRunner::registerTest(new NAME()); \
    void NAME::run()

#define TEST_F(NAME, FIXTURE)                                                           \
    class NAME : public FIXTURE                                                         \
    {                                                                                   \
    public:                                                                             \
        virtual const char *getName() override { return #NAME; }                        \
        virtual void run() override;                                                    \
                                                                                        \
    private:                                                                            \
        static const bool _registered;                                                  \
    };                                                                                  \
    const bool NAME::_registered = ktest::hidden::TestRunner::registerTest(new NAME()); \
    void NAME::run()

#define TEST_T(NAME, TIMEOUT)                                                           \
    class NAME : public ktest::Test                                                     \
    {                                                                                   \
    public:                                                                             \
        NAME() : ktest::Test(TIMEOUT) {}                                                \
        virtual const char *getName() override { return #NAME; }                        \
        virtual void run() override;                                                    \
                                                                                        \
    private:                                                                            \
        static const bool _registered;                                                  \
    };                                                                                  \
    const bool NAME::_registered = ktest::hidden::TestRunner::registerTest(new NAME()); \
    void NAME::run()

#define TEST_F_T(NAME, FIXTURE, TIMEOUT)                                                \
    class NAME : public FIXTURE                                                         \
    {                                                                                   \
    public:                                                                             \
        NAME() : ktest::Test(TIMEOUT) {}                                                \
        virtual const char *getName() override { return #NAME; }                        \
        virtual void run() override;                                                    \
                                                                                        \
    private:                                                                            \
        static const bool _registered;                                                  \
    };                                                                                  \
    const bool NAME::_registered = ktest::hidden::TestRunner::registerTest(new NAME()); \
    void NAME::run()

}

#endif