// Modern Wi-Fi (WPA/WPA2) for Nintendo WFC of DS cartridges on the DSi, see bootloader/source/ds_wifi.c.
#pragma once

#include "ds_wifi.h"        // Copies from https://github.com/jsillick/pokemon-modern-wifi
#include "ds_wifi_module.h"

#define DS_WIFI_LOCATION          0x0CF98000 // Where pokemon-modern-wifi-dsi.bin runs. The same as in nds-bootstrap.
#define DS_WIFI_PATH              "sd:/_nds/pokemon-modern-wifi-dsi.bin"
#define DS_WIFI_SIZE              0x34000
#define DS_WIFI_LOCATION_3DS      0x0DFCC000 // Where Luma3DS puts pokemon-modern-wifi-3ds.bin. The same as in nds-bootstrap.
// The ARM9 puts the core (DSi), the option files that are on (ds_wifi_module.h) and the options here. The bootloader
// keeps this when clearing the RAM.
#define DS_WIFI_BUFFERED_LOCATION 0x02810004
#define DS_WIFI_BUFFERED_SIZE     0x20000
#define DS_WIFI_BUFFERED_CORE_SIZE    0x10000
#define DS_WIFI_BUFFERED_MODULE(i)    (DS_WIFI_BUFFERED_LOCATION + DS_WIFI_BUFFERED_CORE_SIZE + (i) * 0x8000)
#define DS_WIFI_BUFFERED_MODULE_SIZE  0x7FF8
#define DS_WIFI_BUFFERED_OPTIONS      (DS_WIFI_BUFFERED_LOCATION + DS_WIFI_BUFFERED_SIZE - 8) // Magic, options
#define DS_WIFI_BUFFERED_OPTIONS_MAGIC 0x314F5744 // "DWO1"
