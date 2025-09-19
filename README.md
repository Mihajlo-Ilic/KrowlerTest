# Krowler Test
Krowler Test is parallel C++ Unit Test framework.

## Features:
- Simple Syntax:
  Krowler Test calls are simple and descriptive made for easy reading.
- Test Discovery:
  Tests are automatically discovered, no need to register them yourself.
- Checks (For a complete list see documentation folder):
  - Unary comparison
  - Binary comparison
  - String comparison
  - Float comparison
  - Exception checks
    Check if given exception did or didn't occur.
  - Timed checks
    Check wether block of code executes within a given time frame.
- Shuffling of tests randomly or using a given seed:
  Enables you to run tests in a random order.
- Parallel test execution:
  Run tests with multiple runners speeding up testing process.
- Crash safety:
  Tests are ran as a seperate process, making it possible to continue if one test produces a crash.
- Test timeouts:
  Global and individual timeouts per test making sure no infinite loops happen.
  

## Supported platforms:
 - Linux
 - Windows

## Building and installing:
```bash
git clone ...
cd KrowlerTest
mkdir build
cd build
cmake ..
make
```


Now you can either copy it yourself somewhere on your system or install it
```bash
sudo make install
```

## Example Setup:
Create a simple source file test.cpp
```c++
#include <ktest/Test.hpp>

TEST(MY_TEST)
{
    EXPECT_EQ(5, 5);
}
```

Now if you installed the framework with sudo make install.  
In your CMake file

```cmake
cmake_minimum_required(VERSION 3.15)
project(MyTests)

find_package(KrowlerTest)

add_executable(tests test.cpp)

target_link_libraries(tests KrowlerTest KrowlerTestMain)
```

## Cmd line arguments
Krowler Test acts like a running center for unit tests.  
After running the executable it will instantiate a number of runners to execute each test case.  
Those runners will log back the details of execution to the running center.  

Because multiple runners log back values Krowler Test has 2 logging modes:  
- unordered: Immidiate logging when a validation is executed. It's fast but produces scrabled log output its good when you only care if something fails not for the readability of logs.
- ordered (default): Validation logs are buffered into chunks and logged only when the test case finishes. Produces readable logs at small price of performance.

running with --unordered-logging runs krowler tests in unordered mode
```bash
./executable --unordered-logging
```

To run only some tests you can filter them with regex by using the --filter
```bash
./executable --filter regex
```

Your tests are run in order of linking but if you want to shuffle them you can do it with --shuffle
```bash
./executable --shuffle
./executable --shuffle seed
```

if you want to speed up test execution for a large number of tests you can increase number of parallel runners with --num-runners  
This will uniformaly distribute the test cases between runners  
(Note: runners are different processes so they have their own seperate memory they don't share it)
```bash
./executable --num-runners number
```

If you want to set the level of logs you are receiving you can do so with --log-level
- silent: Only failures are logged.
- standard (default): Ran Test cases are logged, and failures.
- verbose: Everything is logged including passed validations.
```bash
./executable --log-level verbose
```