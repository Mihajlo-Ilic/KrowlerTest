// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include <Test.hpp>

#include <cstdlib>
#include <iostream>
#include <cstring>
#include <iostream>
#include <fstream>

using namespace std;

struct Point
{
    public:
    Point(int x1, int y1) : x(x1), y(y1) {}


    int x;
    int y;

    bool operator==(const Point& p)
    {
        return x == p.x && y == p.y;
    }

    friend ostream& operator<<(ostream& os, const Point& dt);
};

struct Point3
{
    public:
    Point3(int x1, int y1, int z1) : x(x1), y(y1), z(z1) {}


    int x;
    int y;
    int z;

    bool operator==(const Point3& p)
    {
        return x == p.x && y == p.y && z == p.z;
    }
};

ostream& operator<<(ostream& os, const Point& p)
{
    os << p.x << " " << p.y;
    return os;
}

TEST(FIRST_TEST)
{
    Point p(1,2);
    Point p2(1,2);

    EXPECT_EQ(p, p2);

    Point3 p3(1,2,3);
    Point3 p32(1,2,3);

    EXPECT_EQ(p3, p32);
}
  
int main(int argc, char** argv)
{
    std::cout << "[ STARTED ] Logger Test" << std::endl;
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