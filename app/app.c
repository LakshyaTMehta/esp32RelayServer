#include "app.h"
#include "esp_log.h"
#include "http_server.h"
#include "mdns.h"
#include "relays.h"

void app_init(void)
{
    relays_init();
}

void app_start(void)
{
    http_server_start();

    // Reachable as http://esp32.local/
    if (mdns_init() == ESP_OK) {
        mdns_hostname_set("esp32");
        mdns_service_add(NULL, "_http", "_tcp", 80, NULL, 0);
        ESP_LOGI("app", "mDNS: esp32.local");
    }
}
