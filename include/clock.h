#pragma once

#include "plc.h"

using namespace plc;

class Clock {
   protected:
    TimeStruct _time;

   public:
    virtual ~Clock() = default;

    /*
     * \brief Возвращает текущее время
     * \retval Время (TimeStruct value)
     */
    virtual TimeStruct now() = 0;

    /*
     * \brief Установка времени
     * \param Время (const TimeStruct ref)
     */
    virtual void setTime(const TimeStruct &time) = 0;

    /*
     * \brief Добавление секунд
     * \param Секунды (uint16_t)
     */
    virtual void addSeconds(uint16_t seconds) = 0;

    /*
     * \brief Добавление минут
     * \param Минуты (uint16_t)
     */
    virtual void addMinutes(uint16_t minutes) = 0;

    /*
     * \brief Добавление часов
     * \param Часы (uint16_t)
     */
    virtual void addHours(uint16_t hours) = 0;

    /*
     * \brief Добавление дней
     * \param Дни (uint16_t)
     */
    virtual void addDays(uint16_t days) = 0;

    /*
     * \brief Добавление лет
     * \param Годы (uint16_t)
     */
    virtual void addYears(uint16_t years) = 0;
};
