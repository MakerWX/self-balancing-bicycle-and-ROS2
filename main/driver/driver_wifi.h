#ifndef _DRIVER_WIFI_H_
#define _DRIVER_WIFI_H_

#include "esp_err.h"
#include <stdint.h>
#include <stdbool.h>

#define WIFI_AP_SSID      "ESP32_Bicycle"
#define WIFI_AP_PASSWORD  "12345678"
#define WIFI_AP_CHANNEL   1
#define WIFI_AP_MAX_CONN  10

esp_err_t wifi_init_ap(void);

char* wifi_get_ap_ip(void);

#endif
