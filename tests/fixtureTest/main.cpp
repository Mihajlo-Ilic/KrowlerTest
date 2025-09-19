// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>

static int gValue = 0;

class ExampleFixture : public ktest::Test
{
    public:

        ExampleFixture() 
        {
            _value = 0;
        }

        void setUp() override
        {
            _value += 2;
            gValue += 2;
        }

        void cleanUp() override
        {
            _value -= 1;
            gValue -= 1;
        }

        int _value;
};

TEST_F(Test1, ExampleFixture)
{
    EXPECT_EQ(gValue, 2);
    EXPECT_EQ(_value, 2);
}

TEST_F(Test2, ExampleFixture)
{
    EXPECT_EQ(gValue, 3);
    EXPECT_EQ(_value, 2);
}

TEST_F(Test3, ExampleFixture)
{
    EXPECT_EQ(gValue, 4);
    EXPECT_EQ(_value, 2);
}
 
int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Fixture Test" << std::endl;
    auto runner = ktest::hidden::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    auto result = runner->runTests();
    if (result != EXIT_SUCCESS)
    {
        std::cout << "[ FAILED ] Some validations failed" << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "[ PASSED ] All validations passed successfully" << std::endl;
    return result;
}