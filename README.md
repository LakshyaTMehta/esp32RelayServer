# esp32RelayServer

ESP-IDF (no Arduino) 4-relay WiFi controller for a NodeMCU-32S. Built from the same template as
esp32CameraServer: `main/` + `components/` are shared, `app/` is the relay logic, `boards/` the hardware.

## HTTP API (port 80, also `http://esp32.local/`)

| Request | Does |
|---|---|
| `GET /relay/<1-4>` | Toggle a relay, returns `Relay N state: ON/OFF` |
| `GET /ssid?value=<ssid>&password=<pw>` | Save new WiFi credentials and reconnect (omit `password` to keep it; empty `value` = back to default network) |
| `GET /version`, `POST /update` | Firmware info / OTA (used by `scripts/deploy.sh`) |

If saved credentials don't connect within 60s it falls back to the default network from
`sdkconfig.defaults.local` (`CONFIG_WIFI_SSID` / `CONFIG_WIFI_PASSWORD`).

Relay pins and ON level are in `boards/nodemcu_esp32s/board/include/board.h`.

## Use

```sh
nix develop
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor   # first time over USB
scripts/deploy.sh <ip>                 # then over WiFi
```
