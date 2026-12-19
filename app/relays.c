#include "relays.h"
#include "board.h"
#include "relay_store.h"
#include "relay_switcher.h"

// The confirmed states: saved to flash, and where the contacts are or are about to be
// (relay_switcher.c moves them a moment later, debounced).
static bool states[RELAY_COUNT];

static uint8_t mask(void)
{
    uint8_t m = 0;
    for (int i = 0; i < RELAY_COUNT; i++) {
        m |= states[i] << i;
    }
    return m;
}

void relays_init(void)
{
    uint8_t saved = relay_store_load();
    for (int i = 0; i < RELAY_COUNT; i++) {
        states[i] = saved & (1 << i);
    }
    relay_switcher_start(saved);
}

int relays_count(void)
{
    return RELAY_COUNT;
}

bool relay_get(int num)
{
    return states[num - 1];
}

void relay_set(int num, bool on)
{
    int i = num - 1;
    if (states[i] == on) {
        return;
    }
    states[i] = on;
    // Saved before anything moves: a reset from the switching load comes back in this state
    relay_store_save(mask());
    relay_switcher_request(i, on);
}

bool relay_toggle(int num)
{
    relay_set(num, !relay_get(num));
    return relay_get(num);
}
