// std::fill(NInventory::CItem* first, NInventory::CItem* last, const NInventory::CItem& value) -- STLport _algobase.h: assign value to every item
// Leaf: ??$fill@PAVCItem@NInventory@@V12@@std@@YIXPAVCItem@NInventory@@0ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C1121. Caller: vector<CItem>::_M_fill_insert 0x005C2831.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
#pragma optimize("s", on)
template void __fastcall std::fill<NInventory::CItem*, NInventory::CItem>(NInventory::CItem*, NInventory::CItem*, const NInventory::CItem&);
