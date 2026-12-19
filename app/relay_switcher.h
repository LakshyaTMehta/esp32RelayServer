#pragma once
#include <stdbool.h>
#include <stdint.h>

// Moves the relays' contacts, in its own task, behind the requests:
//  - not before REPLY_MS after a request, so its HTTP reply is out before the contact
//    moves (switching an inductive load, like a fan, can reset the board);
//  - each relay at most once per DEBOUNCE_MS: requests meanwhile collapse, the last wins
//    (on then off again before it moved: it doesn't move at all).
#define RELAY_REPLY_MS 200
#define RELAY_DEBOUNCE_MS 1000

void relay_switcher_start(uint8_t mask);   // drives every relay to mask (bit 0 = relay 1) at once
void relay_switcher_request(int i, bool on);  // relay index 0..RELAY_COUNT-1
