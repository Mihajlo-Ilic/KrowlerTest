# Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors
import os

max_validations = 10

number_of_tests = 5000

validation_types = [
    "EQUAL",
    "NOT_EQUAL",
    "LESS",
    "LESS_EQUAL",
    "GREATER",
    "GREATER_EQUAL",
    "STRING_EQUAL",
    "STRING_NOT_EQUAL",
    "EXCEPTION",
    "NO_EXCEPTION"
]

def getValidation(j):
    type = validation_types[j % len(validation_types)]
    
    if type == "EQUAL":
        return "\tEXPECT_EQ(1 + 1, 2);\n"
    elif type == "NOT_EQUAL":
        return "\tEXPECT_NE(1 + 1, 3);\n"
    elif type == "LESS":
        return "\tEXPECT_LT(1 + 1, 3);\n"
    elif type == "LESS_EQUAL":
        return "\tEXPECT_LE(1 + 1, 2);\n"
    elif type == "GREATER":
        return "\tEXPECT_GT(3, 1 + 1);\n"
    elif type == "GREATER_EQUAL":
        return "\tEXPECT_GE(2, 1 + 1);\n"
    elif type == "STRING_EQUAL":
        return "\tEXPECT_STRING_EQ(\"hello\", \"hello\");\n"
    elif type == "STRING_NOT_EQUAL":
        return "\tEXPECT_STRING_NE(\"hello\", \"world\");\n"
    elif type == "EXCEPTION":
        return "\tEXPECT_THROW({throw std::runtime_error(\"This is a test exception\");});\n"
    elif type == "NO_EXCEPTION":
        return "\tEXPECT_NO_THROW(int a = 1 + 1;);\n"
    else:
        return "\n"
    

with open("large_test_file.cpp", "w+") as f:

    f.write("// This is a generated large test file for KrowlerTest\n")
    f.write("// It contains a large number of test cases to test performance and scalability.\n// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors \n\n")
    f.write("#include <iostream>\n")
    f.write("#include <string>\n")
    f.write("#include <Test.hpp>\n\n")

    validation = 0

    str = ""
    for i in range(number_of_tests):

        str += f'TEST(TEST_CASE_{i})\n'
        str += '{\n'
        for j in range(max_validations):
            str += getValidation(validation)
            validation += 1

        str += '}\n\n'

        if i % 10 == 0:
            f.write(str)
            str = ""

    f.write(str)
    
    f.write('''
int main(int argc, char** argv)
{
    auto runner = ktest::TestRunner::getInstance();
    runner->parseCmdArguments(argc, argv);

    auto result = runner->runTests();
    return result;
}''')