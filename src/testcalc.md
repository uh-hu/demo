#include <stdio.h>
#include <stdlib.h>

#include "../unity/src/unity.h"
#include "../src/src.h"

void setUp(void) {
    // Optional setup before each test case
}

void tearDown(void) {
    // Optional cleanup after each test case
}

void test_calc_system_state(void){
	TEST_ASSERT_EQUAL(0, calc_system_state(MODE_NONE));
	TEST_ASSERT_EQUAL(10, calc_system_state(MODE_INIT));
	TEST_ASSERT_EQUAL(20, calc_system_state(MODE_RUN));
	TEST_ASSERT_EQUAL(30, calc_system_state(MODE_INIT | MODE_RUN));
	TEST_ASSERT_EQUAL(40, calc_system_state(MODE_RUN| MODE_DEBUG));
	TEST_ASSERT_EQUAL(-1, calc_system_state(MODE_INIT| MODE_DEBUG));
	TEST_ASSERT_EQUAL(-1, calc_system_state(MODE_INIT| MODE_DEBUG));
		TEST_ASSERT_EQUAL(-100, calc_system_state(MODE_SAFE| MODE_SAFE));
	TEST_ASSERT_EQUAL(-100, calc_system_state(MODE_SAFE));
	TEST_ASSERT_EQUAL(-100, calc_system_state(MODE_SAFE| MODE_INIT));
	TEST_ASSERT_EQUAL(0, calc_system_state(MODE_NONE| MODE_NONE));
	TEST_ASSERT_EQUAL(-1, calc_system_state(999));
		TEST_ASSERT_EQUAL(-1, calc_system_state(MODE_DEBUG));
		TEST_ASSERT_EQUAL(-1, calc_system_state(MODE_DEBUG|MODE_INIT));

    
}


int main(void) {
    UNITY_BEGIN();

    RUN_TEST(test_calc_system_state);

    return UNITY_END();
}