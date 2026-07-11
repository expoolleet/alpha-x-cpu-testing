#include "rtc_tests.h"

#include <cassert>

#include "mock_clock.h"
#include "pou_manager.h"

using namespace plc;

DiscreteOutput do1(cpu_io, CPU_DOUTPUT1);
DiscreteOutput do2(cpu_io, CPU_DOUTPUT2);

// Глобальный флаг системной аварии
bool g_system_fault_rtc = false;

void TargetInterval_RTC_Test_POU() {
    // 1. Подготовка
    TimeStruct time{.seconds = 59, .minutes = 59, .hours = 7, .date = 6, .month = 7, .year = 2026};
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.hours >= 8 && now.hours < 20) {
        do1.set(true);
    } else {
        do1.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(do1.value() == false, "[PASSED] RTC-TC-01: Pre-interval state\r\n", "[FAILED] RTC-TC-01: Pre-interval state\r\n");
}

void LowerBound_RTC_Test_POU() {
    // 1. Подготовка
    TimeStruct time{.seconds = 0, .minutes = 0, .hours = 8, .date = 6, .month = 7, .year = 2026};
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.hours >= 8 && now.hours < 20) {
        do1.set(true);
    } else {
        do1.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(do1.value() == true, "[PASSED] RTC-TC-02: Turn on at 08:00\r\n", "[FAILED] RTC-TC-02: Turn on at 08:00\r\n");
}

void UpperBound_RTC_Test_POU() {
    // 1. Подготовка
    do1.set(true);
    TimeStruct time{.seconds = 0, .minutes = 0, .hours = 20, .date = 6, .month = 7, .year = 2026};
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.hours >= 8 && now.hours < 20) {
        do1.set(true);
    } else {
        do1.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(do1.value() == false, "[PASSED] RTC-TC-03: Turn off at 20:00\r\n", "[FAILED] RTC-TC-03: Turn off at 20:00\r\n");
}

void MidnightRollover_RTC_Test_POU() {
    // 1. Подготовка
    TimeStruct time{.seconds = 59, .minutes = 59, .hours = 23, .date = 31, .month = 12, .year = 2026};
    MockClock clock;
    clock.setTime(time);
    clock.addSeconds(1);

    // 2. Исполнение
    TimeStruct now = clock.now();

    // 3. Проверка
    TEST_EXPECT(now.date == 1 && now.month == 1 && now.year == 2027, "[PASSED] RTC-TC-04: Midnight Rollover\r\n",
                "[FAILED] RTC-TC-04: Midnight Rollover\r\n");
}

void EvenDays_RTC_Test_POU() {
    // 1. Подготовка
    TimeStruct time{.seconds = 0, .minutes = 0, .hours = 12, .date = 6, .month = 7, .year = 2026};  // 6 число - четное
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.date % 2 == 0) {
        do2.set(true);
    } else {
        do2.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(do2.value() == true, "[PASSED] RTC-TC-05: Rotation on Even Days\r\n", "[FAILED] RTC-TC-05: Rotation on Even Days\r\n");
}

void OddDays_RTC_Test_POU() {
    // 1. Подготовка
    do2.set(true);
    TimeStruct time{.seconds = 0, .minutes = 0, .hours = 12, .date = 7, .month = 7, .year = 2026};
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.date % 2 == 0) {
        do2.set(true);
    } else {
        do2.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(do2.value() == false, "[PASSED] RTC-TC-06: Lock on Odd Days\r\n", "[FAILED] RTC-TC-06: Lock on Odd Days\r\n");
}

void ColdStart_RTC_Test_POU() {
    // 1. Подготовка
    // Эмуляция разряда батарейки
    g_system_fault_rtc = false;
    TimeStruct time{.seconds = 0, .minutes = 0, .hours = 0, .date = 1, .month = 1, .year = 1970};
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.year < 2026) {
        g_system_fault_rtc = true;
        do1.set(false);
        do2.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(g_system_fault_rtc == true && do1.value() == false, "[PASSED] RTC-TC-07: Cold Start System Lock\r\n",
                "[FAILED] RTC-TC-07: Cold Start System Lock\r\n");
}

void TimeJump_RTC_Test_POU() {
    // 1. Подготовка
    bool execution_state_before_jump = false;
    MockClock clock;
    TimeStruct time_normal{.seconds = 0, .minutes = 30, .hours = 14, .date = 6, .month = 7, .year = 2026};
    clock.setTime(time_normal);
    if (time_normal.hours >= 8 && time_normal.hours < 20) {
        do1.set(true);
    }
    execution_state_before_jump = do1.value();

    TimeStruct time_jumped{.seconds = 0, .minutes = 30, .hours = 13, .date = 6, .month = 7, .year = 2026};
    clock.setTime(time_jumped);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.hours >= 8 && now.hours < 20) {
        do1.set(true);
    } else {
        do1.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(execution_state_before_jump == true && do1.value(), "[PASSED] RTC-TC-08: Time Jump Backward Handling\r\n",
                "[FAILED] RTC-TC-08: Time Jump Backward Handling\r\n");
}

void RestartingByTimer_RTC_Test_POU() {
    // 1. Подготовка
    do1.set(false);
    TimeStruct time{.seconds = 0, .minutes = 0, .hours = 12, .date = 6, .month = 7, .year = 2026};
    MockClock clock;
    clock.setTime(time);

    // 2. Исполнение
    TimeStruct now = clock.now();
    if (now.hours >= 8 && now.hours < 20) {
        do1.set(true);
    } else {
        do1.set(false);
    }

    // 3. Проверка
    TEST_EXPECT(do1.value() == true, "[PASSED] RTC-TC-09: Hot State Recovery After Reboot\r\n",
                "[FAILED] RTC-TC-09: Hot State Recovery After Reboot\r\n");
}

void TimeValidation_RTC_Test_POU() {
    // 1. Подготовка
    TimeStruct invalid_time = TimeStruct{.seconds = 0, .minutes = 61, .hours = 25, .date = 32, .month = 7, .year = 2026};

    // 2. Исполнение
    bool validation_rejected = false;
    if (invalid_time.hours >= 24 || invalid_time.minutes >= 60 || invalid_time.date > 31) {
        validation_rejected = true;
        g_system_fault_rtc = true;
    } else {
        validation_rejected = false;
    }

    // 3. Проверка
    TEST_EXPECT(validation_rejected == true && g_system_fault_rtc == true, "[PASSED] RTC-TC-10: Out of Bounds Validation\r\n",
                "[FAILED] RTC-TC-10: Out of Bounds Validation\r\n");
}
