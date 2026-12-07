// std::vector<NInventory::CItem>::vector(const vector& x) -- STLport copy constructor: the sized base constructor for x.size() items
//   (0x005C0932), then the range copied into the new storage (the __fastcall __uninitialized_copy 0x005C10CC) and the finish set
// Leaf: ??0?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C140E, 60 bytes, thiscall `ret 4`, returns this. Frame-pointer size TU: optimize("s", on)
//   (`push 14h ; pop ecx ; cdq ; idiv ecx` for size(); the allocator and tag temporaries homed at `[ebp+0Bh]`, the dead high byte of the
//   argument slot).
// Identity: Ego_r.pdb + FableWin.pdb ??0?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAE@ABV01@@Z.
// Port (agent DEF44, 2026-12-07; DEF41 / DEF43 NAME_FIXES): from the made-up ??0CRetailVector20_005c140e@@QAE@ABU0@@Z (a local 20-byte
//   stand-in whose calls bound the made-up ?Initialize@CRetailVector20_005c140e@@ and ?UninitCopy_005c10cc@@) onto stlport/fable_containers.h's
//   vector copy constructor with the shared NInventory::CItem, explicitly instantiated. The sized base constructor is declaration only
//   (FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY: it binds 0x005C0932's self, respelt in this run); __uninitialized_copy is the out-of-line
//   __fastcall COMDAT (FABLE_STLP_OUTOFLINE_UNINIT_COPY, the 0x005C1F42 form), whose pick-any copy here reads EQ at 0x005C10CC.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
template std::vector<NInventory::CItem>::vector(const std::vector<NInventory::CItem>&);
