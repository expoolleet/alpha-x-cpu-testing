#pragma once

#include "clock.h"

class SystemClock : public Clock {
   public:
    virtual ~SystemClock() = default;
    TimeStruct now() override;
    void setTime(const TimeStruct &time) override;
    void addSeconds(uint16_t seconds) override;
    void addMinutes(uint16_t minutes) override;
    void addHours(uint16_t hours) override;
    void addDays(uint16_t days) override;
    void addYears(uint16_t years) override;
};
