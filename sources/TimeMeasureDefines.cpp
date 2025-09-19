// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/TimeMeasureDefines.hpp"

std::string ktest::hidden::timeToString(const std::chrono::nanoseconds& time)
{
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(time);
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(time - seconds);
    auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(time - seconds - milliseconds);
    auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(time - seconds - milliseconds - microseconds);

    return std::to_string(seconds.count()) + "s " +
            std::to_string(milliseconds.count()) + "ms " +
            std::to_string(microseconds.count()) + "us " +
            std::to_string(nanoseconds.count()) + "ns";
}