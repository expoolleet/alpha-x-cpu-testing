#include "pou_manager.h"

using namespace plc;

// НАСТРОЙКИ ПЛАНИРОВЩИКА
// Реакция системы на срабатывание Watchdog планировщика
const WATCHDOG_MODE SchedulerConfig::watchdog_mode{WATCHDOG_MODE::SERVICE};
// Реакция системы на HardFault
const HARDFAULT_MODE SchedulerConfig::hardfault_mode{HARDFAULT_MODE::SERVICE};
// Период сохранения retain-переменных
uint8_t RetainConfig::save_time{10};

void PLC_MainSetup() {
    AddPOU(TestRunner_POU, 100, 100);
}
