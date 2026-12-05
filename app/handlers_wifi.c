#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esp_wifi_types.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "handlers.h"
#include "wifi_sta.h"

// Room for the longest SSID/password WiFi allows, plus NUL
#define SSID_MAX 33
#define PASS_MAX 65

// /ssid?value=<ssid>&password=<pw>
//   value empty/missing -> forget saved network, use the default one
//   password missing    -> keep the current password
esp_err_t ssid_handler(httpd_req_t *req)
{
    char ssid[SSID_MAX] = "";
    char pass[PASS_MAX] = "";
    bool has_pass = false;

    size_t qlen = httpd_req_get_url_query_len(req);
    if (qlen > 0) {
        char *q = malloc(qlen + 1);
        if (!q) {
            return httpd_resp_send_500(req);
        }
        httpd_req_get_url_query_str(req, q, qlen + 1);
        esp_err_t s = httpd_query_key_value(q, "value", ssid, sizeof(ssid));
        esp_err_t p = httpd_query_key_value(q, "password", pass, sizeof(pass));
        has_pass = p == ESP_OK;
        free(q);
        if (s == ESP_ERR_HTTPD_RESULT_TRUNC || p == ESP_ERR_HTTPD_RESULT_TRUNC) {
            httpd_resp_set_status(req, "400 Bad Request");
            return httpd_resp_sendstr(req, "SSID or password is too long");
        }
    }

    char msg[64];
    if (ssid[0]) {
        snprintf(msg, sizeof(msg), "Connecting to: %s", ssid);
    } else {
        snprintf(msg, sizeof(msg), "Connecting to: %s", CONFIG_WIFI_SSID);
    }
    httpd_resp_set_type(req, "text/plain");
    httpd_resp_sendstr(req, msg);

    // Let the reply leave before the link drops
    vTaskDelay(pdMS_TO_TICKS(200));
    wifi_set_credentials(ssid, has_pass ? pass : NULL);
    return ESP_OK;
}
