#include "relays.h"
#include "board.h"
#include "driver/gpio.h"

static const int pins[RELAY_COUNT] = RELAY_PINS;
static bool states[RELAY_COUNT];

static void apply(int i)
{
    gpio_set_level(pins[i], states[i] ? RELAY_ON_LEVEL : !RELAY_ON_LEVEL);
}

void relays_init(void)
{
    for (int i = 0; i < RELAY_COUNT; i++) {
        gpio_reset_pin(pins[i]);
        gpio_set_direction(pins[i], GPIO_MODE_OUTPUT);
        states[i] = false;
        apply(i);
    }
}

int relays_count(void)
{
    return RELAY_COUNT;
}

bool relay_toggle(int num)
{
    int i = num - 1;
    states[i] = !states[i];
    apply(i);
    return states[i];
}

bool relay_get(int num)
{
    return states[num - 1];
}

void relay_set(int num, bool on)
{
    int i = num - 1;
    states[i] = on;
    apply(i);
}
