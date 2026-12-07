// std::allocator<NInventory::CItem>::allocate(size_t n, const void*) -- n ? malloc(n * sizeof(CItem)) : 0 (CItem is 0x14 bytes)
// Leaf: ?allocate@?$allocator@VCItem@NInventory@@@std@@QAEPAVCItem@NInventory@@IPBX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005C0436, 28 bytes, thiscall `ret 8`; size-optimised TU.
// Respell (agent DEF45, 2026-12-07, DEF44 NAME_FIXES): an explicit instantiation of the STLport allocator member on
//   stlport/fable_containers.h with engine/NInventory_CTCInventoryBase.h (the 0x005C1F1F set); the spelling the table already binds here
//   (witness 0x005C276C) and that the landed vector<CItem> rows 0x005C0932 / 0x005C2013 call (template structure; a plain std:: spelling).
//   Was the made-up ?allocate@CRetailAllocator_20@@QAEPAUelement@1@KPBX@Z.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
template NInventory::CItem* std::allocator<NInventory::CItem>::allocate(size_t, const void*);
