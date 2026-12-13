#pragma once
#include <stdint.h>

// Relay states as a bitmask (bit 0 = relay 1), kept in NVS across every kind of reset.
uint8_t relay_store_load(void);  // 0 (all OFF) if nothing saved yet
void relay_store_save(uint8_t mask);
