#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_log.h"
#include "handlers.h"
#include "relays.h"

static const char *TAG = "relay";

esp_err_t root_handler(httpd_req_t *req)
{
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, "Hello from ESP32 relay server!");
}

static esp_err_t not_found(httpd_req_t *req)
{
    httpd_resp_set_status(req, HTTPD_404);
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, "Not found; use /relay/<1-4>[/on|/off]");
}

// /relay/<n>      toggle
// /relay/<n>/on   switch on
// /relay/<n>/off  switch off
// (any of them may carry a query string, which is ignored)
esp_err_t relay_handler(httpd_req_t *req)
{
    const char *arg = req->uri + sizeof("/relay/") - 1;
    char *rest;
    long num = strtol(arg, &rest, 10);
    if (rest == arg || num < 1 || num > relays_count()) {
        return not_found(req);
    }

    size_t len = strcspn(rest, "?");
    bool on;
    if (len == 0) {
        on = relay_toggle(num);
    } else if (len == 3 && strncmp(rest, "/on", 3) == 0) {
        relay_set(num, on = true);
    } else if (len == 4 && strncmp(rest, "/off", 4) == 0) {
        relay_set(num, on = false);
    } else {
        return not_found(req);
    }
    ESP_LOGI(TAG, "relay %ld %s", num, on ? "ON" : "OFF");

    char msg[32];
    snprintf(msg, sizeof(msg), "Relay %ld state: %s", num, on ? "ON" : "OFF");
    httpd_resp_set_type(req, "text/plain");
    return httpd_resp_sendstr(req, msg);
}
