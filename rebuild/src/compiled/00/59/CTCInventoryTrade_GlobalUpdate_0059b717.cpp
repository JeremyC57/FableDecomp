// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0059b717 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GlobalUpdate@CTCInventoryTrade@@UAEX_N@Z
// Flags: /O2 /Oy /W3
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

void CTCInventoryTrade::GlobalUpdate(bool paused)
{
    NInventory::CTCInventoryBase::GlobalUpdate(paused);
}
