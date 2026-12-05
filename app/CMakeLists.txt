# Relay server app: toggle relays over HTTP
idf_component_register(
    SRCS
        "app.c"
        "relays.c"
        "http_server.c"
        "handlers_relay.c"
    INCLUDE_DIRS "include"
    REQUIRES board
    PRIV_REQUIRES esp_http_server esp_driver_gpio ota_http
)
