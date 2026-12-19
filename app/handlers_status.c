#include <stdio.h>
#include "handlers.h"
#include "relays.h"

// GET /status -> {"1":"on","2":"off",...}: every relay's state, as switched (and as
// restored from flash after a reset). Reading it changes nothing.
esp_err_t status_handler(httpd_req_t *req)
{
    char json[16 * 8 + 4];
    size_t len = 0;
    json[len++] = '{';
    for (int n = 1; n <= relays_count() && len < sizeof(json) - 16; n++) {
        len += snprintf(json + len, sizeof(json) - len, "%s\"%d\":\"%s\"",
                        n > 1 ? "," : "", n, relay_get(n) ? "on" : "off");
    }
    json[len++] = '}';
    json[len] = '\0';
    httpd_resp_set_type(req, "application/json");
    return httpd_resp_send(req, json, len);
}
