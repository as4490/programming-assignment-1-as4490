/*
 * Programming Assignment 1
 * CS 211 Spring 2026 (Sections 5-8)
 */
#include <stdio.h>
#include <inttypes.h>
#include <assert.h>

#include "pa1.h"

/******************************************************************************
 * Provided functions: consult these as examples for how to work with the data
 ******************************************************************************/
/** check if the provided ASCII character is a valid hexadecimal digit */
bool is_hexdigit(char c)
{
	/* chars represent their codepoints, and the codepoints can be compared just
	like any other number. refer to the ASCII table for more info */
    return 
		(c >= '0' && c <= '9') ||
		(c >= 'a' && c <= 'f') ||
		(c >= 'A' && c <= 'F');
}

/******************************************************************************
 * Your Assignment:
 *     Implement the assigned functions declared in pa1.h. 
 *     You may NOT:
 *      - Use any compiler-supported 128-bit data types (e.g., __int128_t)
 *      - Use macros or functions from any standard library (e.g., <string.h>, <stdio.h>)
 *      - Use dynamic memory allocation (malloc/free)
 *      - Use static or global variables
 *     
 *     Make sure to follow the detailed specifications from pa1.h, including setting 
 *     the error conditions correctly where necessary.
 *     
 *     Consult the Google Doc for further information on everything.
 ******************************************************************************/ 
bool is_valid_digit(char c, uint32_t base)
{
    // TODO: implement me
    return false;
}

// Convert a single digit to its integer value
// Hint: why is base not an argument?
uint64_t digit_to_int(char c)
{
    // TODO: implement me
    return 0;
}

uint32_t get_num_bits_per_digit(uint32_t base)
{
    // TODO: implement me
    return 0;
}

uint64_t get_max_representable_2C_value(uint32_t bit_width)
{
    // TODO: implement me
    return 0;
}

uint64_t get_min_representable_2C_value(uint32_t bit_width)
{
    // TODO: implement me
    return 0;
}

// if the operand is malformed, return {.value = 0, .is_malformed = true}
// if the operand is valid, return {.value = <value>, .is_malformed = false}
// if the operand is valid, but too many bits to fit in the bit width, ignore the extra bits
// input can be 0b0, 0q0, 0o0, 0x0, 0B0, 0Q0, 0O0, 0X0
struct parse_result parse_operand(uint32_t bit_width, const char operand[], int operand_len)
{
    // TODO: check for a malformed input string
    int num_digits = 0;

    // TODO: extract the digits from the string
    for(int digit_idx = 0; digit_idx < num_digits; digit_idx++)
    {
        // TODO: check and parse the digit
    }

    return (struct parse_result){.value = 0, .is_malformed = true};
}

// clamp result to bit_width min/max representable 2s complement value 
// truncate result to bit_width
uint64_t perform_operation(uint32_t bit_width, enum operation_code operation, uint64_t operand_0, uint64_t operand_1)
{
    // TODO: perform the relevant operation
    uint64_t result = 0;
    
    // TODO: return the result clamped to the representable bit_width values
    return result;
}