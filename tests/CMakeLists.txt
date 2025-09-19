# Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors
cmake_minimum_required(VERSION 3.15)

include_directories(../includes)

link_libraries(KrowlerTest)

add_executable(registrationTest registrationTest/test1.cpp
                                registrationTest/test2.cpp
                                registrationTest/main.cpp)
add_test(NAME registrationTest
         COMMAND registrationTest)

add_executable(shuffleTest shuffleTest/main.cpp)
add_test(NAME shuffleTest
         COMMAND shuffleTest --shuffle 444)

add_executable(filterTest filterTest/main.cpp)
add_test(NAME filterTest COMMAND filterTest --filter "FIRST_[0-9]+.*")

add_executable(validatorTest validatorTest/main.cpp)
add_test(NAME validatorTest COMMAND validatorTest)

add_executable(crashTest crashTest/main.cpp)
add_test(NAME crashTest COMMAND crashTest)

set_tests_properties(crashTest PROPERTIES
    WILL_FAIL TRUE
)

add_executable(timeoutTest timeoutTests/globalTimeoutTest.cpp)
add_test(NAME timeoutTest COMMAND timeoutTest)
set_tests_properties(timeoutTest PROPERTIES
    WILL_FAIL TRUE
)

add_executable(timeoutTest2 timeoutTests/globalTimeoutTest2.cpp)
add_test(NAME timeoutTest2 COMMAND timeoutTest2)
set_tests_properties(timeoutTest2 PROPERTIES
    WILL_FAIL TRUE
)

add_executable(timeoutTest3 timeoutTests/performanceTime.cpp)
add_test(NAME timeoutTest3 COMMAND timeoutTest3)
set_tests_properties(timeoutTest3 PROPERTIES
    WILL_FAIL TRUE
)

add_executable(timeoutTest4 timeoutTests/individualTimeout.cpp)
add_test(NAME timeoutTest4 COMMAND timeoutTest4)

add_executable(timeoutTest5 timeoutTests/individualTimeout2.cpp)
add_test(NAME timeoutTest5 COMMAND timeoutTest5)
set_tests_properties(timeoutTest5 PROPERTIES
    WILL_FAIL TRUE
)

add_executable(multiValidatorTest multipleRunnersTests/multi_validation.cpp)
add_test(NAME multiValidatorTest COMMAND multiValidatorTest --num-runners 3)

add_executable(multiCrashTest multipleRunnersTests/multi_crash.cpp)
add_test(NAME multiCrashTest COMMAND multiCrashTest --num-runners 3)
set_tests_properties(multiCrashTest PROPERTIES
    WILL_FAIL TRUE
)

add_executable(multiTimeoutTest multipleRunnersTests/multi_timeout.cpp)
add_test(NAME multiTimeoutTest COMMAND multiTimeoutTest --num-runners 3)
set_tests_properties(multiTimeoutTest PROPERTIES
    WILL_FAIL TRUE
)

add_executable(bufferedOutputTest bufferedOutputTest/main.cpp)
add_test(NAME bufferedOutputTest COMMAND bufferedOutputTest --num-runners 3)
set_tests_properties(bufferedOutputTest PROPERTIES
    WILL_FAIL TRUE
)

add_executable(unbufferedOutputTest unbufferedOutputTest/main.cpp)
add_test(NAME unbufferedOutputTest COMMAND unbufferedOutputTest --num-runners 4 --unordered-logging)
set_tests_properties(unbufferedOutputTest PROPERTIES
    WILL_FAIL TRUE
)

add_executable(fixtureTest fixtureTest/main.cpp)
add_test(NAME fixtureTest COMMAND fixtureTest)

add_executable(seperateMainTest seperateMainTest/test1.cpp
                                seperateMainTest/test2.cpp)
target_link_libraries(seperateMainTest KrowlerTestMain)

add_test(NAME seperateMainTest COMMAND seperateMainTest)

add_executable(parallelTest1 parallelTests/main1.cpp)
target_link_libraries(parallelTest1 KrowlerTestMain)

add_test(NAME parallelTest1 COMMAND parallelTest1)

add_executable(loggerTest loggerTests/main.cpp)
add_test(NAME loggerTest COMMAND loggerTest --log-level verbose)

option(BUILD_PERFORMANCE_TEST "Generate Performance Test (May take long time to compile)" OFF)

if (BUILD_PERFORMANCE_TEST)
	add_executable(performanceTest large_test_file.cpp)
	add_test(NAME performanceTest COMMAND performanceTest)
endif()
