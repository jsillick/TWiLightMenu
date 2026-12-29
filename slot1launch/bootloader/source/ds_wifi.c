// SPDX-License-Identifier: GPL-3.0-or-later
// Modern Wi-Fi (WPA/WPA2) for Nintendo WFC of DS cartridges on the DSi and the 3DS. The Wi-Fi core
// (https://github.com/jsillick/pokemon-modern-wifi) comes from:
// - DSi: the ARM9 puts sd:/_nds/pokemon-modern-wifi-dsi.bin at DS_WIFI_BUFFERED_LOCATION if the file is there. Here it's
//   checked and goes to DS_WIFI_LOCATION, the same place as with nds-bootstrap.
// - 3DS: Luma3DS has put pokemon-modern-wifi-3ds.bin at DS_WIFI_LOCATION_3DS when TWiLight Menu++ was started, like for
//   nds-bootstrap. It's used where it is.
// The option files (ds_wifi_module.h) that are on in sd:/_nds/wifi_options.ini come from the ARM9 on both consoles, so
// that changes in TWiLight Menu++ count on the 3DS, too. They go into their slots right below the core.
// Then it patches the game so that it gets its time (launcher.c in twl_wifi). It drives the Wi-Fi chip with the networks of System Settings
// (connections 4-6) and answers the game's requests for Nintendo WFC. The game keeps the memory above 4 MB for it.
#include <nds/ndstypes.h>

#include "../../ds_wifi_slot1.h"
#include "common/tonccpy.h"

#define REG_SCFG_EXT7 (*(vu32*)0x04004008)

static bool isIntact(const DswHeader* core, const u32 addr) {
	const DslInfo* info = (const DslInfo*)(core + 1);
	return core->magic == DSW_MAGIC && core->startAddr == addr
		&& core->endAddr > addr && core->endAddr <= addr + DS_WIFI_SIZE && (core->endAddr & 3) == 0
		&& info->magic == DSL_MAGIC && info->coreSize <= core->endAddr - addr && info->coreSize <= DS_WIFI_BUFFERED_CORE_SIZE
		&& info->start > addr && info->start < core->endAddr
		&& dswCalcSum(core) == info->sum;
}

// Puts the option files that the ARM9 buffered into their slots below the core at coreStart, and 0 into the first word
// of the others, so that the core doesn't take what Luma3DS or an earlier launch left there.
static void placeModules(const u32 coreStart) {
	const u32* buffered = (const u32*)DS_WIFI_BUFFERED_OPTIONS;
	const u32 options = (buffered[0] == DS_WIFI_BUFFERED_OPTIONS_MAGIC ? buffered[1] : 0);
	for (u32 i = 0; i < DSW_MODULE_COUNT; i++) {
		const DswModule* module = (const DswModule*)DS_WIFI_BUFFERED_MODULE(i);
		u32* slot = (u32*)DSW_MODULE_SLOT(coreStart, i);
		if ((options & dswModuleOption(i)) && module->fileSize <= DS_WIFI_BUFFERED_MODULE_SIZE
		 && dswModuleReady(module, coreStart, i)) {
			tonccpy(slot, module, module->fileSize);
		} else {
			*slot = 0;
		}
	}
}

static bool start(const DswHeader* core) {
	u32 (*start)(u32*, u32, u32) = (void*)((const DslInfo*)(core + 1))->start;
	u32 newExt;
	return start(&newExt, REG_SCFG_EXT7, 0) == 1;
}

// Only for DS games, after their code and header are in memory and before anything else patches their interrupts.
// Returns 1 (DSi) or 2 (3DS) if it runs, and the game must then keep the memory above 4 MB. 0 if not.
int startDsWifi(void) {
	const DswHeader* buffered = (const DswHeader*)DS_WIFI_BUFFERED_LOCATION;
	int res = 0;
	if (isIntact(buffered, DS_WIFI_LOCATION)) {
		const DslInfo* info = (const DslInfo*)(buffered + 1);
		tonccpy((u8*)DS_WIFI_LOCATION, buffered, info->coreSize);
		toncset((u8*)DS_WIFI_LOCATION + info->coreSize, 0, buffered->endAddr - DS_WIFI_LOCATION - info->coreSize);

		const DswHeader* core = (const DswHeader*)DS_WIFI_LOCATION;
		if (isIntact(core, DS_WIFI_LOCATION)) {
			placeModules(DS_WIFI_LOCATION);
			if (start(core)) res = 1;
		}
	} else {
		const DswHeader* core = (const DswHeader*)DS_WIFI_LOCATION_3DS;
		if (isIntact(core, DS_WIFI_LOCATION_3DS)) {
			const DslInfo* info = (const DslInfo*)(core + 1);
			toncset((u8*)DS_WIFI_LOCATION_3DS + info->coreSize, 0, core->endAddr - DS_WIFI_LOCATION_3DS - info->coreSize);
			placeModules(DS_WIFI_LOCATION_3DS);
			if (start(core)) res = 2;
		}
	}
	toncset((u8*)DS_WIFI_BUFFERED_LOCATION, 0, DS_WIFI_BUFFERED_SIZE);
	return res;
}
