#pragma once
#include "esp_http_server.h"

esp_err_t root_handler(httpd_req_t *req);   // GET /
esp_err_t relay_handler(httpd_req_t *req);  // GET /relay/<n>[/on|/off]
esp_err_t status_handler(httpd_req_t *req); // GET /status
