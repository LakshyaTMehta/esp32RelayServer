// NodeMCU-32S pin map.
// Every board under boards/ provides a board.h; the app only includes "board.h".
#pragma once

// Relay module inputs, relay 1..4
#define RELAY_COUNT 4
#define RELAY_PINS {33, 25, 26, 27}

// GPIO level that switches a relay ON. Most opto-isolated relay modules are
// active-LOW (0). The 4-channel LED board on this NodeMCU is active-LOW.
#define RELAY_ON_LEVEL 0
