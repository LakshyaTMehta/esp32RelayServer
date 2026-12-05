#include <stdio.h>
#include <stdlib.h>
#include "esp_log.h"
#include "handlers.h"
#include "relays.h"

static const char *TAG = "relay";

esp_err_t root_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, "Hello from ESP32 relay server!");
}

esp_err_t relay_handler(httpd_req_t *req)
{
    // uri is "/relay/<n>" (possibly followed by a query string)
    const char *arg = req->uri + sizeof("/relay/") - 1;
    char *end;
    long num = strtol(arg, &end, 10);
    if (end == arg || (*end && *end != '?') || num < 1 || num > relays_count()) {
        httpd_resp_set_status(req, HTTPD_404);
        httpd_resp_set_type(req, "text/plain");
        return httpd_resp_sendstr(req, "Not found; use relay number 1, 2, 3, or 4");
    }

    bool on = relay_toggle(num);
    ESP_LOGI(TAG, "relay %ld %s", num, on ? "ON" : "OFF");

    char msg[32];
    snprintf(msg, sizeof(msg), "Relay %ld state: %s", num, on ? "ON" : "OFF");
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, msg);
}
