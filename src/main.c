/*
 * Programming Assignment 1
 * CS 211 Spring 2026 (Sections 5-8)
 */
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <inttypes.h>

#include "pa1.h"

/*
 * This program simulates N-bit arithmetic operations (0 < N <= 64) with operands 
 * provided as ASCII strings.
 * 
 * Input: 
 *     - bit_width: the number of bits to use for the operation
 *     - operation: the operation to perform
 *     - operand_0: the first operand given as an ASCII string
 *     - operand_1: the second operand given as an ASCII string
 * 
 * Step 1: parse_operand()
 *     - parse each operand into a raw bit representation stored as a uint64_t.
 *     - if the string is invalid, return 0 and an error.
 *     - if the string contains too many bits (e.g., 8 bits for a 5-bit bit_width), ignore the extra bits.
 *     - if the string is too short, pad the left with 0s.
 * 
 * Step 2: perform_operation()
 *     - perform the requested operation on the two operands.
 *     - if the result causes an overflow, clamp the result to the maximum/minimum representable value.
 *     
 * Examples:
 *    -  bit_width=5
 *        - operand_0: "0x10" -> Parsed: (uint64_t)0x0000_0000_0000_0010
 *        - operand_1: "0xff" -> Parsed: (uint64_t)0x0000_0000_0000_001f
 *        - result: (uint64_t)0x0000_0000_0000_001f
 *
 * Operands are provided in one of four possible bases: 
 *     - binary (e.g., 0b1101)
 *     - quaternary (e.g., 0q12)
 *     - octal (e.g., 0o37)
 *     - hexadecimal (e.g., 0x1a)
 */

/* Possible error cases for parse_operand() */
enum test_error_code 
{
    ERROR_NONE           = 0, 
    ERROR_OP_0_MALFORMED = 1,
    ERROR_OP_1_MALFORMED = 2
};

/* Definition of test cases for you to work with*/
struct pa1_test_case
{
    // inputs
    uint32_t bit_width;
    enum operation_code operation;
    const char *operand_0;
    const char *operand_1;

    // results
    uint64_t expected_operand_0;
    uint64_t expected_operand_1;
    uint64_t expected_result;
    enum test_error_code expected_error;
};

struct pa1_test_case test_cases[] = 
{
    // 1-bit ADD tests
    {1,  OP_ADD, "0b1", "0B0", 0x1, 0x0, 0x1, ERROR_NONE}, // (-1) + 0 = -1
    {1,  OP_ADD, "0q1", "0Q0", 0x1, 0x0, 0x1, ERROR_NONE}, // (-1) + 0 = -1
    {1,  OP_ADD, "0o1", "0O0", 0x1, 0x0, 0x1, ERROR_NONE}, // (-1) + 0 = -1
    {1,  OP_ADD, "0x1", "0X0", 0x1, 0x0, 0x1, ERROR_NONE}, // (-1) + 0 = -1
    
    // 64-bit ADD tests
    {64, OP_ADD, "0b1111111111111111111111111111111111111111111111111111111111111111", "0x1", 0xffffffffffffffff, 0x1, 0x0, ERROR_NONE}, // (-1) + 1 = 0
    {64, OP_ADD, "0q33333333333333333333333333333333",                                 "0x1", 0xffffffffffffffff, 0x1, 0x0, ERROR_NONE}, // (-1) + 1 = 0
    {64, OP_ADD, "0o1777777777777777777777",                                           "0x1", 0xffffffffffffffff, 0x1, 0x0, ERROR_NONE}, // (-1) + 1 = 0
    {64, OP_ADD, "0xffffffffffffffff",                                                 "0x1", 0xffffffffffffffff, 0x1, 0x0, ERROR_NONE}, // (-1) + 1 = 0

    // 64-bit SUB tests
    {64, OP_SUB, "0xffffffffffffffff", "0xffffffffffffffff", 0xffffffffffffffff, 0xffffffffffffffff, 0x0,                ERROR_NONE}, // (-1) - (-1) = 0
    {64, OP_SUB, "0xffffffffffffffff", "0x1",                0xffffffffffffffff, 0x1,                0xfffffffffffffffe, ERROR_NONE}, // (-1) - 1 = -2
    {64, OP_SUB, "0x0",                "0x1",                0x0,                0x1,                0xffffffffffffffff, ERROR_NONE}, // 0 - 1 = -1

    // random tests
    {4,  OP_ADD, "0b0111",     "0x1",        0b0111     , 0x1,        0x7,        ERROR_NONE}, // 7 + 1 = -8
    {4,  OP_ADD, "0o10",       "0x1",        010        , 0x1,        0x9,        ERROR_NONE}, // −8 + 1 = -7
    {5,  OP_ADD, "0x0F",       "0b00001",    0x0F       , 0b00001,    0xf,        ERROR_NONE}, // 15 + 1 = 15
    {8,  OP_ADD, "0xFF",       "0b00000001", 0xFF       , 0b00000001, 0x00,       ERROR_NONE}, // −1 + 1 = 0
    {8,  OP_SUB, "0b00000000", "0x80",       0b00000000 , 0x80,       0x80,       ERROR_NONE}, // 0 − (−128) = -128
    {8,  OP_ADD, "0o377",      "0xFF",       0377       , 0xFF,       0xFE,       ERROR_NONE}, // −1 + (−1) = -2
    {12, OP_ADD, "0x7FF",      "0b0",        0x7FF      , 0b0,        0x7FF,      ERROR_NONE}, // 2047 + 0 = (2047)
    {16, OP_ADD, "0x7FFF",     "0x7FFF",     0x7FFF     , 0x7FFF,     0x7FFF,     ERROR_NONE}, // 32767 + 32767 = 32767
    {16, OP_SUB, "0x8000",     "0x0001",     0x8000     , 0x0001,     0x8000,     ERROR_NONE}, // −32768 − 1 = (32767)
    {32, OP_ADD, "0x7FFFFFFF", "0xFFFFFFFF", 0x7FFFFFFF , 0xFFFFFFFF, 0x7FFFFFFE, ERROR_NONE}, // MAX + (−1) = MAX - 1
    {32, OP_SUB, "0x80000000", "0b1",        0x80000000 , 0b1,        0x80000000, ERROR_NONE}, // MIN + (−1) = MIN

    // bit string too long 
    {4,  OP_ADD, "0b01001010",    "0b1111111111111111111111111111111111111111111111111111111111111111", 0xa,  0xf,  0x9,  ERROR_NONE},  // −6 + (-1) = -7
    {5,  OP_ADD, "0q31231232131", "0q33333333333333333333333333333333",                                 0x1d, 0x1f, 0x1c,  ERROR_NONE}, // -3 + (-1) = -4
    {6,  OP_ADD, "0o6135674",     "0o1777777777777777777777",                                           0x3c, 0x3f, 0x3b, ERROR_NONE}, // -4 + (-1) = -5
    {7,  OP_SUB, "0x1111111",     "0xffffffffffffffff",                                                 0x11, 0x7f, 0x12, ERROR_NONE}, // 17 - (−1) = 18
    
    // pos/neg overflow
    
    // error cases
    {12, OP_SUB, "",    "0b1",  0, 1, 0, ERROR_OP_0_MALFORMED},
    {12, OP_SUB, "0b1", "0",    1, 0, 0, ERROR_OP_1_MALFORMED},
    {12, OP_SUB, "123", "0b1",  0, 1, 0, ERROR_OP_0_MALFORMED},
    {12, OP_SUB, "010", "110",  0, 0, 0, ERROR_OP_0_MALFORMED},
    {12, OP_SUB, "0x1", "0g33", 1, 0, 0, ERROR_OP_1_MALFORMED}
    
    /*
     * TODO: Add your own test cases here! The test cases above are just examples.
     *
     * Hint: make sure to test all possible error cases!
     */
};

/* Run a single test case. Returns true if the test case passed, false otherwise. */
bool run_pa1_test_case(struct pa1_test_case tc) 
{
    // sanity-check the test case
    assert(tc.bit_width > 0 && tc.bit_width <= 64);
    assert(tc.operation == OP_ADD || tc.operation == OP_SUB);
    
    // parse both operands
    struct parse_result operand_0 = parse_operand(tc.bit_width, tc.operand_0, strlen(tc.operand_0));
    if(operand_0.is_malformed) 
    {
        if(tc.expected_error != ERROR_OP_0_MALFORMED) {
            printf("    Operand 0 reported malformed: (%s @ %"PRIu32" bits) but expected no error\n", tc.operand_0, tc.bit_width);
            return false;
        }
        return true;
    }
    if(operand_0.value != tc.expected_operand_0) 
    {
        printf("    Operand 0 parsed value: 0x%"PRIx64" but expected 0x%"PRIx64"\n", operand_0.value, tc.expected_operand_0);
        return false;
    }

    struct parse_result operand_1 = parse_operand(tc.bit_width, tc.operand_1, strlen(tc.operand_1));
    if(operand_1.is_malformed) 
    {
        if(tc.expected_error != ERROR_OP_1_MALFORMED) {
            printf("    Operand 1 reported malformed: (%s @ %"PRIu32" bits) but expected no error\n", tc.operand_1, tc.bit_width);
            return false;
        }
        return true;
    }
    if(operand_1.value != tc.expected_operand_1) 
    {
        printf("    Operand 1 parsed value: 0x%"PRIx64" but expected 0x%"PRIx64"\n", operand_1.value, tc.expected_operand_1);
        return false;
    }
    
    // perform the requested operation
    uint64_t result = perform_operation(tc.bit_width, tc.operation, operand_0.value, operand_1.value);
    if(result != tc.expected_result) {
        printf("    Computed: 0x%"PRIx64" %c 0x%"PRIx64" = 0x%"PRIx64" but expected 0x%"PRIx64"\n",
            operand_0.value, tc.operation, operand_1.value, result, tc.expected_result);
        return false;
    }

    // success!
    return true;
}

int main(int argc, char **argv)
{
    // run each test case and report any failed test cases
    uint32_t passed_tests = 0;
    size_t num_test_cases = sizeof(test_cases) / sizeof(test_cases[0]);
    for(uint32_t test_case_idx = 0; test_case_idx < num_test_cases; test_case_idx++)
    {
        printf("> Running test_cases[%2u / %2zu]: \"%s %c %s = 0x%"PRIx64"\" @ %u bits\n",
            test_case_idx, num_test_cases, 
            test_cases[test_case_idx].operand_0,
            test_cases[test_case_idx].operation,
            test_cases[test_case_idx].operand_1,
            test_cases[test_case_idx].expected_result,
            test_cases[test_case_idx].bit_width);
        
        if(run_pa1_test_case(test_cases[test_case_idx]))
            passed_tests++;
        else
            printf("%stest_cases[%2u] failed!%s\n", ANSI_COLOR_RED, test_case_idx, ANSI_COLOR_RESET);
    }

    puts("Testing complete!");
    if(passed_tests == num_test_cases)
        printf("%sAll %u test cases passed!%s\n", ANSI_COLOR_GREEN, passed_tests, ANSI_COLOR_RESET);
    else
        printf("%sPassed %u of %zu test cases!%s\n", ANSI_COLOR_RED, passed_tests, num_test_cases, ANSI_COLOR_RESET);
    return EXIT_SUCCESS;
}