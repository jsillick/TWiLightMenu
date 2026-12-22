// Modern Wi-Fi (WPA/WPA2) for Nintendo WFC of DS cartridges on the DSi, see bootloader/source/ds_wifi.c.
#pragma once

#include "ds_wifi.h" // A copy from https://github.com/jsillick/gen4-modern-wifi

#define DS_WIFI_LOCATION          0x0CF98000 // Where gen4-modern-wifi-dsi.bin runs. The same as in nds-bootstrap.
#define DS_WIFI_PATH              "sd:/_nds/gen4-modern-wifi-dsi.bin"
#define DS_WIFI_SIZE              0x34000
#define DS_WIFI_LOCATION_3DS      0x0DFCC000 // Where Luma3DS puts gen4-modern-wifi-3ds.bin. The same as in nds-bootstrap.
#define DS_WIFI_BUFFERED_LOCATION 0x02810004 // The ARM9 puts it here. The bootloader keeps this when clearing the RAM.
#define DS_WIFI_BUFFERED_SIZE     0x10000
