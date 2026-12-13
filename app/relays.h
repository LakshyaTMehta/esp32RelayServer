#pragma once
#include <stdbool.h>

// Relays are numbered 1..RELAY_COUNT. States survive every reset (saved in NVS).
void relays_init(void);
int relays_count(void);
bool relay_toggle(int num);  // returns the new state
void relay_set(int num, bool on);
bool relay_get(int num);
