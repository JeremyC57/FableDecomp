// __stdcall free function: clear the byte pointed to by the SECOND argument.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005b3065 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnItemSelected@CTCInventoryTrade@@UAEXJAA_N@Z
// Flags: /O2 /Oy /W3
// Size mode: 0x005B3065 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYTRADE_PROCESSTRADEACTION
#define FABLE_RETAIL_TRADE_DESTRUCTOR_PASS33
#define FABLE_RETAIL_CTCINVENTORYBASE_GLOBALUPDATE
#include "engine/CTCInventoryTrade.h"

void CTCInventoryTrade::OnItemSelected(long, bool& handled)
{
    handled = false;
}
