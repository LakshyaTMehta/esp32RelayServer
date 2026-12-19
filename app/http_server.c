#include "http_server.h"
#include "esp_log.h"
#include "handlers.h"
#include "ota_http.h"

static const char *TAG = "http";

void http_server_start(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();
    config.uri_match_fn = httpd_uri_match_wildcard;  // for /relay/*

    httpd_handle_t server = NULL;
    if (httpd_start(&server, &config) != ESP_OK) {
        ESP_LOGE(TAG, "failed to start");
        return;
    }

    const httpd_uri_t routes[] = {
        {.uri = "/", .method = HTTP_GET, .handler = root_handler},
        {.uri = "/relay/*", .method = HTTP_GET, .handler = relay_handler},
        {.uri = "/status", .method = HTTP_GET, .handler = status_handler},
    };
    for (size_t i = 0; i < sizeof(routes) / sizeof(routes[0]); i++) {
        httpd_register_uri_handler(server, &routes[i]);
    }

    // Nothing here touches flash/PSRAM from interrupts, so no prepare hook.
    ota_http_register(server, NULL);
    ESP_LOGI(TAG, "web server on port %u", config.server_port);
}
