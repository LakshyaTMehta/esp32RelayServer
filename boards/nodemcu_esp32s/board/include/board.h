// NodeMCU-32S pin map.
// Every board under boards/ provides a board.h; the app only includes "board.h".
#pragma once

// Relay module inputs, relay 1..4
#define RELAY_COUNT 4
#define RELAY_PINS {25, 26, 27, 32}

// GPIO level that switches a relay ON. Most opto-isolated relay modules are
// active-LOW (set 0); the original sketch drove HIGH for ON.
#define RELAY_ON_LEVEL 1
