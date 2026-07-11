#pragma once

#include <etl/string.h>

#include "plc.h"

using namespace plc;

inline uint16_t g_test_failed = 0;
inline uint16_t g_test_total_tests = 0;

inline void TEST_EXPECT(bool condition, etl::string_view pass_message, etl::string_view fail_message) {
    if (condition) {
        print_debug(pass_message);
    } else {
        print_debug(fail_message);
        ++g_test_failed;
    }
    ++g_test_total_tests;
}
