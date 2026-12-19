#pragma once
#include <stdbool.h>

// Relays are numbered 1..RELAY_COUNT. A state set here is confirmed: saved in NVS (it
// survives every reset) before the contact moves, which relay_switcher.c does a moment
// later, debounced. relay_get() gives the confirmed state.
void relays_init(void);
int relays_count(void);
bool relay_toggle(int num);  // returns the new state
void relay_set(int num, bool on);
bool relay_get(int num);
