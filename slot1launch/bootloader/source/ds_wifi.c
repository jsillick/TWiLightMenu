// SPDX-License-Identifier: GPL-3.0-or-later
// Modern Wi-Fi (WPA/WPA2) for Nintendo WFC of DS cartridges on the DSi. The ARM9 puts the Wi-Fi core
// (https://github.com/jsillick/gen4-modern-wifi) from sd:/_nds/gen4-modern-wifi-dsi.bin at DS_WIFI_BUFFERED_LOCATION if the file is
// there. Here it's checked and goes to DS_WIFI_LOCATION, the same place as with nds-bootstrap, and patches the
// game so that it gets its time (launcher.c in twl_wifi). It drives the Wi-Fi chip with the networks of System Settings
// (connections 4-6) and answers the game's requests for Nintendo WFC. The game keeps the memory above 4 MB for it.
#include <nds/ndstypes.h>

#include "../../ds_wifi_slot1.h"
#include "common/tonccpy.h"

#define REG_SCFG_EXT7 (*(vu32*)0x04004008)

static bool isIntact(const DswHeader* core) {
	const DslInfo* info = (const DslInfo*)(core + 1);
	return core->magic == DSW_MAGIC && core->startAddr == DS_WIFI_LOCATION
		&& core->endAddr > DS_WIFI_LOCATION && core->endAddr <= DS_WIFI_LOCATION + DS_WIFI_SIZE && (core->endAddr & 3) == 0
		&& info->magic == DSL_MAGIC && info->coreSize <= core->endAddr - DS_WIFI_LOCATION && info->coreSize <= DS_WIFI_BUFFERED_SIZE
		&& info->start > DS_WIFI_LOCATION && info->start < core->endAddr
		&& dswCalcSum(core) == info->sum;
}

// Only for DS games, after their code and header are in memory and before anything else patches their interrupts.
// Returns whether the game must keep the memory above 4 MB.
bool startDsWifi(void) {
	const DswHeader* buffered = (const DswHeader*)DS_WIFI_BUFFERED_LOCATION;
	bool res = false;
	if (isIntact(buffered)) {
		const DslInfo* info = (const DslInfo*)(buffered + 1);
		tonccpy((u8*)DS_WIFI_LOCATION, buffered, info->coreSize);
		toncset((u8*)DS_WIFI_LOCATION + info->coreSize, 0, buffered->endAddr - DS_WIFI_LOCATION - info->coreSize);

		const DswHeader* core = (const DswHeader*)DS_WIFI_LOCATION;
		if (isIntact(core)) {
			u32 (*start)(u32*, u32, u32) = (void*)((const DslInfo*)(core + 1))->start;
			u32 newExt;
			res = (start(&newExt, REG_SCFG_EXT7, 0) == 1);
		}
	}
	toncset((u8*)DS_WIFI_BUFFERED_LOCATION, 0, DS_WIFI_BUFFERED_SIZE);
	return res;
}
