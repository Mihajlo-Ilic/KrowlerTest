// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#ifndef TIME_MEASURE_DEFINES_HPP
#define TIME_MEASURE_DEFINES_HPP

#include <chrono>
#include <string>

namespace ktest
{
    namespace hidden
    {
        #define NANOSECONDS(x) std::chrono::nanoseconds(x)
        #define MICROSECONDS(x) std::chrono::microseconds(x)
        #define MILLISECONDS(x) std::chrono::milliseconds(x)
        #define SECONDS(x) std::chrono::seconds(x)
        #define MINUTES(x) std::chrono::minutes(x)
        #define HOURS(x) std::chrono::hours(x)

        std::string timeToString(const std::chrono::nanoseconds& time);
    }
}

#endif // TIME_MEASURE_DEFINES_HPP