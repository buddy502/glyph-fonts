/*
    Third party CUnit for testing C function capabilities
*/

#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <stdint.h>

#include <atlas/atlas.h>

// Test CodePoint for unicode values and correct string values
void test_getCodePoint(void)
{
    unsigned char str[] = u8"\u20AC";
    uint8_t idx = 1;
    long codepoint = getCodePoint(str, idx);

    // temporary safety measure for now
    CU_ASSERT(str[0] == 'U' && str[1] == '+');
    CU_ASSERT(codepoint);
}
