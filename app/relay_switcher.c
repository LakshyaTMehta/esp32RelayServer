#include "relay_switcher.h"
#include <stdint.h>
#include "board.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "relay";
static const int pins[RELAY_COUNT] = RELAY_PINS;

// Written by request() (HTTP task), read by the switcher task: under the lock
static bool wanted[RELAY_COUNT];
static int64_t asked_at[RELAY_COUNT];     // µs, esp_timer
static portMUX_TYPE lock = portMUX_INITIALIZER_UNLOCKED;

// The switcher task's own
static bool driven[RELAY_COUNT];
static int64_t moved_at[RELAY_COUNT];
static TaskHandle_t task;

static void drive(int i, bool on)
{
    gpio_set_level(pins[i], on ? RELAY_ON_LEVEL : !RELAY_ON_LEVEL);
    driven[i] = on;
}

// When relay i may move to `want` (µs), or 0 when it is there already
static int64_t due(int i, bool want, int64_t asked)
{
    if (want == driven[i]) {
        return 0;
    }
    int64_t after_reply = asked + RELAY_REPLY_MS * 1000LL;
    int64_t after_last = moved_at[i] + RELAY_DEBOUNCE_MS * 1000LL;
    return after_reply > after_last ? after_reply : after_last;
}

static void run(void *arg)
{
    for (;;) {
        int64_t now = esp_timer_get_time();
        int64_t next = INT64_MAX;
        for (int i = 0; i < RELAY_COUNT; i++) {
            portENTER_CRITICAL(&lock);
            bool want = wanted[i];
            int64_t asked = asked_at[i];
            portEXIT_CRITICAL(&lock);

            int64_t at = due(i, want, asked);
            if (at == 0) {
                continue;
            }
            if (at <= now) {
                drive(i, want);
                moved_at[i] = now;
                ESP_LOGI(TAG, "relay %d switched %s", i + 1, want ? "ON" : "OFF");
            } else if (at < next) {
                next = at;
            }
        }
        TickType_t wait = next == INT64_MAX ? portMAX_DELAY : pdMS_TO_TICKS((next - now) / 1000) + 1;
        ulTaskNotifyTake(pdTRUE, wait);  // woken early by a new request
    }
}

void relay_switcher_start(uint8_t mask)
{
    for (int i = 0; i < RELAY_COUNT; i++) {
        gpio_reset_pin(pins[i]);
        gpio_set_direction(pins[i], GPIO_MODE_OUTPUT);
        wanted[i] = mask & (1 << i);
        drive(i, wanted[i]);
        moved_at[i] = -RELAY_DEBOUNCE_MS * 1000LL;  // free to move right away
    }
    xTaskCreate(run, "relays", 3072, NULL, 5, &task);
}

void relay_switcher_request(int i, bool on)
{
    portENTER_CRITICAL(&lock);
    wanted[i] = on;
    asked_at[i] = esp_timer_get_time();
    portEXIT_CRITICAL(&lock);
    xTaskNotifyGive(task);
}
