// std::vector<NInventory::CCategory>::_M_clear() -- destroys every category (out-of-line __destroy_aux<CCategory*> 0x005C2A8E), then frees
//   the storage (the inline null-tested free of allocator::deallocate)
// Leaf: ?_M_clear@?$vector@VCCategory@NInventory@@V?$allocator@VCCategory@NInventory@@@std@@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C2C42, 35 bytes; size-optimised TU: `push ecx` homes the __false_type tag, the begin / end pair goes
//   in ecx / edx to the __fastcall __destroy_aux, then `test ; je ; push ; call free ; pop ecx`.
// Port (agent DEF45, 2026-12-07, DEF44 NAME_FIXES): the 0x005C1F1F recipe (vector<NInventory::CItem>::_M_clear) with NInventory::CCategory:
//   an explicit instantiation on stlport/fable_containers.h (__destroy_aux declared __fastcall, the dispatch forced inline) and
//   engine/NInventory_CTCInventoryBase.h; the spelling is STLport's protected _M_clear (template structure; no PDB carries it). Was the
//   made-up free ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z calling the made-up ?AutoTinyFinishRead_005c2a8e@@YIXPAX0PAD@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"

template void std::vector<NInventory::CCategory>::_M_clear();
