// std::vector<NInventory::CItem>::push_back(const NInventory::CItem& x) -- STLport append: copy-construct x at _M_finish when there is room
//   (the out-of-line NInventory::CItem copy constructor 0x005C08E6) and advance, else _M_insert_overflow (0x005C276C) for one element at the end
// Leaf: ?push_back@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXABVCItem@NInventory@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2996, 56 bytes, thiscall `ret 4`; frame-pointer size-optimised TU (`push ebp ; mov ebp,esp`,
//   the empty __false_type tag homed in the dead argument slot `[ebp+0Bh]`).
// Identity: Ego_r.pdb + FableWin.pdb ?push_back@?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAEXABVCItem@NInventory@@@Z;
//   its callees are the landed NInventory::CItem copy constructor 0x005C08E6 (??0CItem@NInventory@@QAE@ABV01@@Z) and
//   vector<NInventory::CItem>::_M_insert_overflow 0x005C276C (the __false_type overload); its callers are CCategory::
//   GetAllInventoryItemsOfTypeInCategory 0x005BF9B5, GetAllNonEmptyInventoryItemsInCategory 0x005BF97D and ConfiscateItems 0x005BFB01.
// Shape: STLport 4.6 push_back exactly (the 0x0049417D / 0x005BBA94 form): placement new's null test, `this` kept in esi.
// Port (agent DEF43, 2026-12-07; DEF40 / DEF41 NAME_FIXES 005c1e30, DEF42 HELD): from the generated stand-in
//   ?PushBack_CElement20_005c08e6_005c2996@CRetailVector_CElement20_005c08e6@@ onto the shared stlport/fable_containers.h vector and the
//   NInventory::CItem of engine/NInventory_CTCInventoryBase.h (CONFISCATED). The made-up ??0CElement20_005c08e6@@ and InsertGrow binders go.
// Model: explicit instantiation emits the member as its own COMDAT, as retail kept the used inline member.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/NInventory_CTCInventoryBase.h"

template void std::vector<NInventory::CItem>::push_back(const NInventory::CItem&);
