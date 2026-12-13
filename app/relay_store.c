#include "relay_store.h"
#include "esp_log.h"
#include "nvs.h"

static const char *TAG = "relay_store";
static const char *NS = "relays";
static const char *KEY = "states";

uint8_t relay_store_load(void)
{
    nvs_handle_t h;
    uint8_t mask = 0;
    if (nvs_open(NS, NVS_READONLY, &h) == ESP_OK) {
        nvs_get_u8(h, KEY, &mask);
        nvs_close(h);
    }
    ESP_LOGI(TAG, "restored 0x%02x", mask);
    return mask;
}

void relay_store_save(uint8_t mask)
{
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READWRITE, &h) != ESP_OK) {
        ESP_LOGE(TAG, "nvs open failed");
        return;
    }
    if (nvs_set_u8(h, KEY, mask) != ESP_OK || nvs_commit(h) != ESP_OK) {
        ESP_LOGE(TAG, "save failed");
    }
    nvs_close(h);
}
