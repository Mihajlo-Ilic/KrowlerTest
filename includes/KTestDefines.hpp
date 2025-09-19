// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#ifndef KTEST_DEFINES_HPP
#define KTEST_DEFINES_HPP

#include <cstddef>
#include <utility>

#ifndef KTEST_MAX_RUNNERS
    #define KTEST_MAX_RUNNERS 32
#endif

#if defined(_WIN32) || defined(_WIN64)
    #define PROCESS_HANDLE void*
#else
    #define PROCESS_HANDLE int
#endif

namespace ktest
{
    namespace hidden
    {
        const size_t RUNNER_LOG_BUFFER_INITIAL_SIZE = 8 * 1024; // 8 KB

        const size_t MESSAGE_MAX_SIZE = 4096;

        using test_range = std::pair<size_t, size_t>;
    }
}

#endif // KTEST_DEFINES_HPP