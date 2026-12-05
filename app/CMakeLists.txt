# Relay server app: toggle relays over HTTP, change WiFi at runtime
idf_component_register(
    SRCS
        "app.c"
        "relays.c"
        "http_server.c"
        "handlers_relay.c"
        "handlers_wifi.c"
    INCLUDE_DIRS "include"
    REQUIRES board
    PRIV_REQUIRES esp_http_server esp_driver_gpio esp_wifi wifi_sta ota_http
)
