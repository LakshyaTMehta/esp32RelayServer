# esp32RelayServer

ESP-IDF (no Arduino) 4-relay WiFi controller for a NodeMCU-32S. Built from the same template as
esp32CameraServer: `main/` + `components/` are shared, `app/` is the relay logic, `boards/` the hardware.

## HTTP API (port 80, also `http://esp32.local/`)

| Request | Does |
|---|---|
| `GET /relay/<1-4>` | Toggle a relay, returns `Relay N state: ON/OFF` |
| `GET /relay/<1-4>/on`, `/off` | Switch a relay on or off explicitly (same reply) |
| `GET /status` | Every relay's state, `{"1":"on","2":"off",...}`; changes nothing |
| `GET /version`, `POST /update` | Firmware info / OTA (used by `scripts/deploy.sh`) |

WiFi credentials live in untracked `sdkconfig.defaults.local`. To switch networks, edit them and
redeploy over OTA (`scripts/deploy.sh <ip>`) while the board is still on the old network.

A switch is confirmed before anything moves: the new state is saved to flash and the reply sent,
and the contact moves 200 ms later (switching an inductive load, like a fan, can reset the board;
it then comes back in the confirmed state). Each relay moves at most once a second: requests in
between collapse and the last one wins. Saved states are restored on every boot (power cut,
brownout, crash, OTA). `/status` and every reply give the confirmed state.

Relay pins and ON level are in `boards/nodemcu_esp32s/board/include/board.h`.

## Use

```sh
nix develop
idf.py build
idf.py -p /dev/ttyUSB0 flash monitor   # first time over USB
scripts/deploy.sh <ip>                 # then over WiFi
```
