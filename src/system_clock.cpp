#include "system_clock.h"

TimeStruct SystemClock::now() {
    return RTC.getTimeStruct();
}

void SystemClock::setTime(const TimeStruct &time) {
    RTC.setTime(time);
}

void SystemClock::addSeconds(uint16_t seconds) {
    TimeStruct time = RTC.getTimeStruct();
    int64_t unix = time_menu::GetTimeFromStruct(time);
    unix += seconds;
    RTC.setTime(time_menu::GetTimeStruct(unix));
}

void SystemClock::addMinutes(uint16_t minutes) {
    TimeStruct time = RTC.getTimeStruct();
    int64_t unix = time_menu::GetTimeFromStruct(time);
    unix += minutes * 60;
    RTC.setTime(time_menu::GetTimeStruct(unix));
}

void SystemClock::addHours(uint16_t hours) {
    TimeStruct time = RTC.getTimeStruct();
    int64_t unix = time_menu::GetTimeFromStruct(time);
    unix += hours * 3600;
    RTC.setTime(time_menu::GetTimeStruct(unix));
}

void SystemClock::addDays(uint16_t days) {
    TimeStruct time = RTC.getTimeStruct();
    int64_t unix = time_menu::GetTimeFromStruct(time);
    unix += days * 86400;
    RTC.setTime(time_menu::GetTimeStruct(unix));
}

void SystemClock::addYears(uint16_t years) {
    TimeStruct time = RTC.getTimeStruct();
    int64_t unix = time_menu::GetTimeFromStruct(time);
    unix += years * 31'536'000;
    TimeStruct newTime = time_menu::GetTimeStruct(unix);
    if (newTime.month == 2 && newTime.date == 29) {
        if (newTime.year % 4 == 0 && (newTime.year % 100 != 0 || newTime.year % 400 == 0)) {
            newTime.date = 28;
        }
    }
    RTC.setTime(newTime);
}
