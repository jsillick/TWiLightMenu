// Modern Wi-Fi (WPA/WPA2) for Nintendo WFC of DS cartridges on the DSi, see bootloader/source/ds_wifi.c.
#pragma once

#include "twl_wifi/include/ds_wifi.h"

#define DS_WIFI_LOCATION          0x0CF98000 // Where twl_wifi is built for (Makefile). The same as in nds-bootstrap.
#define DS_WIFI_SIZE              0x34000
#define DS_WIFI_BUFFERED_LOCATION 0x02810004 // The ARM9 puts it here. The bootloader keeps this when clearing the RAM.
#define DS_WIFI_BUFFERED_SIZE     0x10000
