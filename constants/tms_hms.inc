#ifndef GUARD_CONSTANTS_TMS_HMS_INC
#define GUARD_CONSTANTS_TMS_HMS_INC

#include "constants/tms_hms.h"

/* Expands to:
* enum_start ITEM_TM01
* enum ITEM_TM_FOCUS_PUNCH
* ...
* enum_start ITEM_HM01
* enum ITEM_HM_CUT
* ... */
#define EQUIV_TM(id) enum ITEM_TM_ ## id;
#define EQUIV_HM(id) enum ITEM_HM_ ## id;
	enum_start ITEM_TM01
FOREACH_TM_ORIGINAL(EQUIV_TM)
	enum_start ITEM_HM01
FOREACH_HM(EQUIV_HM)

	@ Extra TMs have explicit, non-contiguous item IDs.
	.equiv ITEM_TM_VACUUM_WAVE, ITEM_TM101
	.equiv ITEM_TM_HYPER_VOICE, ITEM_TM102
	.equiv ITEM_TM_ROOST, ITEM_TM103
	.equiv ITEM_TM_LEECH_LIFE, ITEM_TM104
	.equiv ITEM_TM_HEX, ITEM_TM105
#undef EQUIV_TM
#undef EQUIV_HM

#endif @ GUARD_CONSTANTS_TMS_HMS_INC
