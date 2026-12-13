#include "relays.h"
#include "board.h"
#include "relay_store.h"
#include "driver/gpio.h"

static const int pins[RELAY_COUNT] = RELAY_PINS;
static bool states[RELAY_COUNT];

static void apply(int i)
{
    gpio_set_level(pins[i], states[i] ? RELAY_ON_LEVEL : !RELAY_ON_LEVEL);
}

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
        gpio_reset_pin(pins[i]);
        gpio_set_direction(pins[i], GPIO_MODE_OUTPUT);
        states[i] = saved & (1 << i);
        apply(i);
    }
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
    // Save before switching: an inductive load can reset the board the instant the contact opens.
    relay_store_save(mask());
    apply(i);
}

bool relay_toggle(int num)
{
    relay_set(num, !relay_get(num));
    return relay_get(num);
}
