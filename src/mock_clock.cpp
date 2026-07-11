#include "mock_clock.h"

TimeStruct MockClock::now() {
    return _time;
}

void MockClock::setTime(const TimeStruct &time) {
    _time = time;
}

void MockClock::addSeconds(uint16_t seconds) {
    int64_t unix = time_menu::GetTimeFromStruct(_time);
    unix += seconds;
    _time = time_menu::GetTimeStruct(unix);
}

void MockClock::addMinutes(uint16_t minutes) {
    int64_t unix = time_menu::GetTimeFromStruct(_time);
    unix += minutes * 60;
    _time = time_menu::GetTimeStruct(unix);
}

void MockClock::addHours(uint16_t hours) {
    int64_t unix = time_menu::GetTimeFromStruct(_time);
    unix += hours * 3600;
    _time = time_menu::GetTimeStruct(unix);
}

void MockClock::addDays(uint16_t days) {
    int64_t unix = time_menu::GetTimeFromStruct(_time);
    unix += days * 86400;
    _time = time_menu::GetTimeStruct(unix);
}

void MockClock::addYears(uint16_t years) {
    int64_t unix = time_menu::GetTimeFromStruct(_time);
    unix += years * 31'536'000;
    TimeStruct newTime = time_menu::GetTimeStruct(unix);
    if (newTime.month == 2 && newTime.date == 29) {
        if (newTime.year % 4 == 0 && (newTime.year % 100 != 0 || newTime.year % 400 == 0)) {
            newTime.date = 28;
        }
    }
    _time = newTime;
}
