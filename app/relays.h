#pragma once
#include <stdbool.h>

// Relays are numbered 1..RELAY_COUNT. All start OFF.
void relays_init(void);
int relays_count(void);
bool relay_toggle(int num);  // returns the new state
bool relay_get(int num);
