#include "etl/string.h"
#include "pou_manager.h"
#include "rtc_tests.h"

void TestRunner_POU() {
    static bool init = false;

    if (!init) {
        init = true;

        g_test_failed = 0;
        g_test_total_tests = 0;

        print_debug("Testing began\r\n");
        TargetInterval_RTC_Test_POU();
        LowerBound_RTC_Test_POU();
        UpperBound_RTC_Test_POU();
        MidnightRollover_RTC_Test_POU();
        OddDays_RTC_Test_POU();
        EvenDays_RTC_Test_POU();
        ColdStart_RTC_Test_POU();
        TimeJump_RTC_Test_POU();
        RestartingByTimer_RTC_Test_POU();
        TimeValidation_RTC_Test_POU();
        print_debug("Total tests passed: %d /", g_test_total_tests - g_test_failed);
        print_debug("%d\r\n", g_test_total_tests);
    }
}
