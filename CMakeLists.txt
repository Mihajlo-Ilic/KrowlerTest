# Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors
cmake_minimum_required(VERSION 3.15)
project(KrowlerTest VERSION 1.0 LANGUAGES CXX)

#Krowler Test version
set(KROWLER_VERSION_MAJOR 0 CACHE STRING "major version" FORCE)
set(KROWLER_VERSION_MINOR 0 CACHE STRING "minor version" FORCE)
set(KROWLER_VERSION_PATCH 1 CACHE STRING "minor version" FORCE)
set(KROWLER_VERSION ${KROWLER_VERSION_MAJOR}.${KROWLER_VERSION_MINOR}.${KROWLER_VERSION_PATCH} CACHE STRING "version" FORCE)

option(BUILD_TESTS "Generate Tests for Krowler Test FrameWork" OFF)

set(SOURCES 
    sources/CmdParser.cpp
    sources/Logger.cpp
    sources/Test.cpp
    sources/TimeMeasureDefines.cpp
    sources/Validators.cpp
)

set(HEADERS
    includes/CmdParser.hpp
    includes/KTestDefines.hpp
    includes/Logger.hpp
    includes/Test.hpp
    includes/TimeMeasureDefines.hpp
    includes/Validators.hpp
)

if (UNIX)
    set(SOURCES ${SOURCES}
        sources/UnixRunner.cpp
    )
elseif(WIN32)
    set(SOURCES ${SOURCES}
        sources/WindowsRunner.cpp
    )
else()
    message(FATAL_ERROR "Unsupported platform. Only UNIX and Windows are supported.")
endif()

configure_file("sources/config.hpp.in" "${CMAKE_CURRENT_BINARY_DIR}/config_impl.hpp")

add_library(KrowlerTest ${SOURCES})

add_library(KrowlerTestMain sources/KTestMain.cpp)

target_include_directories(KrowlerTestMain PRIVATE includes)

install(TARGETS KrowlerTest KrowlerTestMain EXPORT KrowlerTestTargets)

install(FILES ${HEADERS} DESTINATION include/ktest)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/config_impl.hpp DESTINATION include/ktest)

install(EXPORT KrowlerTestTargets DESTINATION lib/cmake/KrowlerTest FILE KrowlerTestConfig.cmake)

if (BUILD_TESTS)
    add_subdirectory(tests)
endif()