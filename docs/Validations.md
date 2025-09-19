# Test Cases
Krowler Test uses a given set of validations to confirm the integrity of your code with unit testing.  
Writing validations is done inside of test cases.  
Test cases are given a name for better readability, and also supplied their individual values like timeout.  
Every test case has a global timeout of 10 seconds unless specified otherwise by cmd line arguments or by passing timeout value.

## Test(Test Name)
Regular test 
```c++
TEST(MyTest)
{
    EXPECT_EQ(1, 1);
}
```

## TEST_T(Test Name, Timeout)
Regular test with a custom timeout
```c++
TEST_T(MyTest, SECONDS(5))
{
    EXPECT_EQ(1, 1);
}
```

# Test Fixtures
Krowler Test also supports fixtures.  
If your tests use a commong setup/teardown code you can make them share a fixture, and put your setup/teardown code there.

```c++
class ExampleFixture : public ktest::Test
{
    public:
        void setUp() override
        {
        }

        void cleanUp() override
        {
        }
};

TEST_F(MyTest, ExampleFixture)
{

}

TEST_F_T(MyTest, ExampleFixture, SECONDS(5))
{
    EXPECT_EQ(1, 1);
}
```

# Validations
Validations are main way setting expectations in your tests and comparing them with actual values.  
They will dictate if the test they are in will pass or fail.  
Depending on the logging level they will log out the results of comparisons.  
If you have a custom data type and want it logged, you can overload the << operator.  
They are supposed to be written only inside of TEST constructs.  
Writing them in functions not used in TEST constructs or in detached threads will result in undefined behaviour!
## Unary Validations

### EXPECT_TRUE(EXPRESSION)
Validate if the expression is true
```c++
EXPECT_TRUE(5 == 5); // passes
EXPECT_TRUE(5 == 4); // fails
```

### EXPECT_FALSE(EXPRESSION)
Validate if the expression is false
```c++
EXPECT_FALSE(5 == 5); // fails
EXPECT_FALSE(5 == 4); // passes
```

## Binary Validations
### EXPECT_EQ(LEFT, RIGHT)
Validate if the left and right side match with == operand
```c++
EXPECT_EQ(1, 1); // passes
EXPECT_EQ(2, 1); // fails
```

### EXPECT_NE(LEFT, RIGHT)
Validate if the left and right side don't match with != operand
```c++
EXPECT_NE(2, 1); // passes
EXPECT_NE(1, 1); // fails
```

### EXPECT_LT(LEFT, RIGHT)
Validate if the left is lesser then right side with < operand
```c++
EXPECT_LT(0, 1); // passes
EXPECT_LT(1, 1); // fails
```

### EXPECT_LE(LEFT, RIGHT)
Validate if the left is lesser or equal to right side with <= operand
```c++
EXPECT_LE(0, 1); // passes
EXPECT_LE(1, 1); // passes
EXPECT_LE(2, 1); // fails
```

### EXPECT_GT(LEFT, RIGHT)
Validate if the left is greater then right side with > operand
```c++
EXPECT_LE(0, 1); // fails
EXPECT_LE(2, 1); // passes
```

### EXPECT_GE(LEFT, RIGHT)
Validate if the left is greater or euqal to right side with >= operand
```c++
EXPECT_LE(0, 1); // fails
EXPECT_LE(1, 1); // passes
EXPECT_LE(2, 1); // passes
```

## Floating number validations
Familty of validations for comparison of 2 floating numbers within epsilon radius
### EXPECT_FLOAT_EQ(LEFT, RIGHT)
Validate if the left and right numbers are equal uses numeric limits epsilon constant
### EXPECT_FLOAT_NE(LEFT, RIGHT)
Validate if the left and right numbers are not equal uses numeric limits epsilon constant
### EXPECT_FLOAT_EQ_EPS(LEFT, RIGHT, EPS)
Validate if the left and right numbers are equal using given epsilon
Validates if the C-style strings are equal
```c++
EXPECT_FLOAT_EQ_EPS(0.00300f, 0.00301f, 0.0001f); // passes
EXPECT_FLOAT_EQ_EPS(0.00300f, 0.00301f, 0.00001f); // fails
```
### EXPECT_FLOAT_NE_EPS(LEFT, RIGHT, EPS)
Validate if the left and right numbers are not equal using given epsilon
```c++
EXPECT_FLOAT_NE_EPS(0.00300f, 0.00301f, 0.0001f); // fails
EXPECT_FLOAT_NE_EPS(0.00300f, 0.00301f, 0.00001f); // passes
```

## C-style string validations 
### EXPECT_STRING_EQ(LEFT, RIGHT)
Validates if the C-style strings are equal
```c++
EXPECT_STRING_EQ("abc", "ab"); // fails
EXPECT_STRING_EQ("abc", "abc"); // passes
```

### EXPECT_STRING_NE(LEFT, RIGHT)
Validates if the C-style strings are not equal
```c++
EXPECT_STRING_NE("abc", "ab"); // passes
EXPECT_STRING_NE("abc", "abc"); // fails
```

### EXPECT_STRING_CASE_EQ(LEFT, RIGHT)
Validates if the C-style strings are equal ignoring case
```c++
EXPECT_STRING_CASE_EQ("abc", "ab"); // fails
EXPECT_STRING_CASE_EQ("aBc", "abC"); // passes
```

## Exception Validations
Familty of Validations used to verify the occurence of exceptions for given expression.
### EXPECT_STD_THROW(EXPRESSION)
Validates if the expression produces an std::exception
```c++
EXPECT_STD_THROW({
    throw std::runtime_error("This is a test exception");
}); // passes

EXPECT_STD_THROW({
    throw custom_exception("This is a test exception");
}); // fails
```

### EXPECT_THROW(EXPRESSION)
Validates if any exception occured
```c++
EXPECT_THROW({
    throw std::runtime_error("This is a test exception");
}); // passes

EXPECT_STD_THROW({
    throw custom_exception("This is a test exception");
}); // passes

EXPECT_THROW({
        int a = 5;
}); // fails
```

### EXPECT_EXCEPTION(EXPRESSION, EXCEPTION)
Validates if the given exception occured
```c++
EXPECT_EXCEPTION({
    throw std::runtime_error("This is a test exception");
}, std::runtime_error); // passes

EXPECT_EXCEPTION({
    throw std::runtime_error("This is a test exception");
}, std::invalid_argument); // fails
```

### EXPECT_NO_THROW(EXPRESSION)
Validates if no exception occured
```c++
EXPECT_NO_THROW({
    throw custom_exception("This is a test exception");
}); // fails

EXPECT_NO_THROW({
    int a = 5;
}); // passes
```

## Timed Validations
Familty of Validations used to validate if given expressions occur in wanted interval of time

### EXPECT_TIME_LE(TIME, EXPRESSION)
Validates if the given expression occurs in less or equal interval of given time.
```c++
EXPECT_TIME_LE(SECONDS(5), { my_func(5); });
```

### EXPECT_TIME_GE(TIME, EXPRESSION)
Validates if the given expression occurs in greater or equal interval of given time.
```c++
EXPECT_TIME_GE(SECONDS(5), { my_func(5); });
```

### EXPECT_AVG_TIME_LE(TIME, COUNT, EXPRESSION)
Validates if the average time it took to run the expression count times took less then given time.
```c++
EXPECT_AVG_TIME_LE(SECONDS(5), 10, { my_func(5); });
```