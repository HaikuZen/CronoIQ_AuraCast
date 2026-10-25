// Runtime configuration: loaded from /sdcard/config.json, else compiled defaults.
#pragma once

#include <stdbool.h>

typedef struct {
    char wifi_ssid[33];
    char wifi_pass[65];
    char tz[48];            // POSIX TZ string
    char ntp_server[64];
    char provider[24];      // visualcrossing | openmeteo | openweathermap
    char weather_key[96];
    char location[80];      // "lat,lon" (all providers) or a place name (VC only)
    char city[48];          // optional display label; empty = auto place-name lookup
    bool units_metric;      // true: degC ; false: degF
    int  forecast_days;     // 1..5
    int  temp_offset_dc;    // SHTC3 correction, tenths of degC (e.g. -40 = -4.0 C)

    // Optional hyperlocal current-conditions overlay via the CML Telegram bot
    // (@CML_robot), reached through a small self-hosted bridge (see
    // tools/telegram_cml_bridge.py and the README) since talking to real
    // Telegram accounts/bots isn't something firmware can do directly. When
    // enabled, these fields win over the primary provider's current
    // temp/humidity/condition each fetch; the primary provider's multi-day
    // forecast is unaffected.
    bool telegram_enabled;
    char telegram_bridge_url[80];   // e.g. "http://192.168.1.50:8765"
    char telegram_bridge_token[48]; // optional shared secret; "" = bridge has no auth
    char telegram_locality[48];     // passed to the bridge, e.g. "Milano Arbe"

    bool from_sd;           // true if any value came from the SD card
} app_config_t;

// Reads the config once. Safe to call before or after the SD card is mounted.
// On a successful SD read the settings are also mirrored into NVS; if the
// card/file is absent or invalid on a later boot, that saved copy is used
// instead of falling straight back to compiled defaults. The function always
// succeeds.
void app_config_load(void);

const app_config_t *app_config_get(void);
