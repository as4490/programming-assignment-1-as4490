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
/**
 * Input: a single ASCII codepoint, which potentially encodes a hexadecimal digit
 *
 * Output: whether or not that character encodes a valid hexdigit (0-9, a-f, A-F)
 */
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
 *     Make sure to follow the detailed function specifications.
 *     
 *     Consult the assignment handout for further information
 ******************************************************************************/ 
/**
 * Input: 
 *     c: a single ASCII codepoint, which potentially encodes a valid digit in the given base
 *     base: the base of the number we are working in
 *
 * Output: whether or not that character encodes a valid digit in the given base
 * 
 * Assumptions: 
 *     - base is guaranteed to be one of 2, 4, 8, 16
 */
bool is_valid_digit(char c, uint32_t base)
{
    if (base == 2) 
    {
        return (c >= '0' && c <= '1' ); 
    } 
    else if (base == 4) {
        return (c >= '0' && c <= '3' );
    } 
    else if (base == 8) {
        return (c >= '0' && c <= '7' );
    } 
    else if (base == 16) {
        return (c >= '0' && c <= '9' ) || (c >= 'a' && c <= 'f' ) || (c >= 'A' && c <= 'F' );
    }
    return false;
}

/**
 * Input: 
 *     c: a single ASCII codepoint, which encodes a valid digit in the base we are working in
 *
 * Output: the integer value of the given digit
 *
 * Assumptions: 
 *     - c is guaranteed to be a valid digit in the base we are working in
 *
 * Hint: consider why base is not an argument
 */
uint64_t digit_to_int(char c)
{
    if (c >= '0' && c <= '9') 
    {
        return (c - '0');
    } 
    else if (c >= 'A' && c <= 'F') {
        return (c - 'A' + 10);
    } 
    else if (c >= 'a' && c <= 'f') {
        return (c - 'a' + 10);
    }

    return 0;
}

/**
 * Input: 
 *     base: the base of the number we are working in
 *
 * Output: the number of bits per digit in the given base
 * 
 * Assumptions: 
 *     - base is guaranteed to be one of 2, 4, 8, 16
 */
uint32_t get_num_bits_per_digit(uint32_t base)
{
    if (base == 2) 
    {
        return 1;
    } 
    else if (base == 4) {
        return 2;
    } 
    else if (base == 8) {
        return 3;
    } 
    else if (base == 16) {
        return 4;
    }
    return 0;
}

/**
 * Input: 
 *     bit_width: the number of bits in the 2's complement representation
 *
 * Output: the maximum value that can be represented in the given bit width
 * 
 * Assumptions: 
 *     - bit_width is guaranteed to be in range [1, 64] inclusive
 */
uint64_t get_max_representable_2C_value(uint32_t bit_width)
{
    uint64_t total = 1;
    uint64_t multiplier = bit_width - 1;
    while (multiplier > 0) 
    {
        total = total * 2;
        multiplier = multiplier - 1;
    }
    
    return (total - 1);
}

/**
 * Input: 
 *     bit_width: the number of bits in the 2's complement representation
 *
 * Output: the minimum value that can be represented in the given bit width
 * 
 * Assumptions: 
 *     - bit_width is guaranteed to be in range [1, 64] inclusive
 */
uint64_t get_min_representable_2C_value(uint32_t bit_width)
{
    uint16_t total = 1;
    uint64_t multiplier = bit_width - 1;
    while (multiplier > 0) 
    {
        total = total * 2;
        multiplier = multiplier - 1;
    }
    
    return (total);
}



/**
 * Input: 
 *     bit_width: the number of bits in the 2's complement representation
 *     operand: the operand string (e.g. "0b101", "0q123", "0o777", "0xabc")
 *     operand_len: the number of characters in the operand string (not including the null terminator)
 *
 * Output: the parsed value and whether it is malformed
 *     - if the operand is malformed, return {.value = 0, .is_malformed = true}
 *     - if the operand is valid, return {.value = <value>, .is_malformed = false}
 *     - if the operand is valid, but has more digits than can be represented in the given bit width, ignore the extra most significant bits
 *         - all extra bits beyond bit_width must be set to zero (i.e., do not sign extend the representation)
 *     - valid inputs include prefixes of {0b, 0B, 0q, 0Q, 0o, 0O, 0x, 0X} followed by at least one valid digit in the corresponding base
 * 
 * Assumptions: 
 *     - bit_width is guaranteed to be in range [1, 64] inclusive
 *     - operand is guaranteed to be a null-terminated C string
 *     - operand_len is guaranteed to match the length of the operand string (not including the null terminator)
 *
 * Examples of operand strings:
 *     - Valid: {"0b101", "0B101", "0q123", "0Q123", "0o777", "0O777", "0xabc", "0Xabc"}
 *     - Invalid: {"", "0b", "gg", "OX0"}
 */
struct parse_result parse_operand(uint32_t bit_width, const char operand[], int operand_len)
{
    if (operand_len <= 2) 
    {
        return (struct parse_result){0, true};
    }
    if (operand[0] != '0') 
    {
        return (struct parse_result){0, true};
    }

    uint32_t thebase = 0;

    if (operand[1] == 'b' || operand[1] == 'B') 
    {
        (thebase = 2);
    } 
    else if (operand[1] == 'q' || operand[1] == 'Q') {
        (thebase = 4);
    } 
    else if (operand[1] == 'o' || operand[1] == 'O') {
        (thebase = 8);
    } 
    else if (operand[1] == 'x' || operand[1] == 'X') {
        (thebase = 16);
    } 
    else {
        return (struct parse_result){0, true};
    }


    uint64_t v = 0;

    // TODO: check for a malformed input string
    int num_digits = operand_len - 2;

    // TODO: extract the digits from the string
    for(int digit_idx = 0; digit_idx < num_digits; digit_idx++)
    {
        char c = operand [digit_idx + 2];
            if (!is_valid_digit(c, thebase)) 
            {
                return (struct parse_result){0, true};
            }
        uint64_t digit_value = digit_to_int(c);
        v = v * thebase + digit_value;
    }
    if (bit_width < 64) 
    {
        uint64_t m = 0;
        for (uint32_t i = 0; i < bit_width; i++) 
        {
            m = m * 2 + 1;
        }
        v = v & m;

    }

    return (struct parse_result){v, false};

}



/**
 * Input: 
 *     bit_width: the number of bits in the 2's complement representation
 *     operation: the operation to perform
 *     operand_0: the first operand
 *     operand_1: the second operand
 *
 * Output: the result of the operation
 *     - if the operation results in an overflow or underflow, clamp the result to the min/max representable 2s complement value
 *     - all extra bits beyond bit_width must be set to zero (i.e., do not sign extend the representation)
 *
 * Assumptions: 
 *     - bit_width is guaranteed to be in range [1, 64] inclusive
 *     - operand_0 and operand_1 are guaranteed to be in the format returned by parse_operand
 */
uint64_t perform_operation(uint32_t bit_width, enum operation_code operation, uint64_t operand_0, uint64_t operand_1)
{
    uint64_t  bit = 1;
    for (uint32_t i = 1; i < bit_width; i = i + 1) 
    {
        bit = bit * 2;
    }
    uint64_t twidth = bit * 2;
 
    int64_t x;
    int64_t y;

    if (bit_width == 64) 
    {
        x = (int64_t)operand_0;
        y = (int64_t)operand_1;
    }
    else {
        if (operand_0 & bit) 
        {
            x = (int64_t)operand_0 - (int64_t)twidth;
        } 
        else 
        {
            x = (int64_t)operand_0;

        }
        if (operand_1 & bit) 
        {
            y = (int64_t)operand_1 - (int64_t)twidth;
        } 
        else 
        {
            y = (int64_t)operand_1;
        }
    }

    
    // TODO: perform the relevant operation
    int64_t result = 0;
    
    if (operation == OP_ADD) {
        result = x + y;
    }
    else if (operation == OP_SUB) {
        result = x - y;
    }

    int64_t max =  (int64_t)(bit - 1);
    int64_t min = -(int64_t)bit;
    // TODO: return the result clamped to the representable bit_width values
    if (result > max) 
    {
        result = max;
    } 
    else if (result < min) {
        result = min;
    }
    uint64_t final = 0;
    if (result < 0) 
    {
        final = (uint64_t)(result + twidth);
    }
    else 
    {
        final = (uint64_t)result;
    }
    if (bit_width < 64) 
    {
       final = final << (64 - bit_width);
       final = final >> (64 - bit_width);
    }
    return final;
}