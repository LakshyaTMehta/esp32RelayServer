# Relay server app: toggle relays over HTTP
idf_component_register(
    SRCS
        "app.c"
        "relays.c"
        "relay_store.c"
        "http_server.c"
        "handlers_relay.c"
        "handlers_status.c"
    INCLUDE_DIRS "include"
    REQUIRES board
    PRIV_REQUIRES esp_http_server esp_driver_gpio nvs_flash ota_http
)
