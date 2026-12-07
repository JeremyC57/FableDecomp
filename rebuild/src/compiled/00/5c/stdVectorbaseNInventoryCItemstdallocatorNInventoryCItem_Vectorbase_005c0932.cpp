// std::_Vector_base<NInventory::CItem, std::allocator<NInventory::CItem> >::_Vector_base(size_t n, const allocator<NInventory::CItem>& a) --
//   STLport vector base sized constructor for inventory items: null the three pointers, allocate n records, finish = start, end of
//   storage = start + n
// Leaf: ??0?$_Vector_base@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAE@IABV?$allocator@VCItem@NInventory@@@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C0932, 51 bytes, `ret 8` (thiscall: n and the allocator reference on the stack; returns
//   this); size-optimised TU (`lea ecx,[ebx+ebx*4] ; lea eax,[eax+ecx*4]` = start + n*20).
// Only caller: vector<NInventory::CItem>'s copy constructor 0x005C140E. Callee: std::allocator<NInventory::CItem>::allocate(n, 0) 0x005C0436,
//   called on the end-of-storage proxy (`lea edi,[esi+8] ; mov ecx,edi`; the allocator is the proxy's empty base).
// Identity: template structure (STLport 4.6 _vector.h `_Vector_base(size_t __n, const _Alloc& __a)`); no PDB set carries a _Vector_base
//   spelling for this element; the auto-re-candidates label already names std::_Vector_base<NInventory::CItem, ...>.
// Respell (agent DEF44, 2026-12-07; DEF43 NAME_FIXES 005c0932): the self named a global CItem (`??0?$_Vector_base@UCItem@@...`, a local
//   STLport stand-in over engine/CItem.h); now stlport/fable_containers.h's _Vector_base with the shared NInventory::CItem (0x14 bytes,
//   FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED), explicitly instantiated. allocator<NInventory::CItem>::allocate is declared as an explicit
//   specialization (retail calls it out of line), binding the spelling the table already binds at 0x005C0436 (witness 005c276c); the made-up
//   global-CItem ?allocate@?$allocator@UCItem@@@std@@ binder goes.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
namespace std {
template<> NInventory::CItem* allocator<NInventory::CItem>::allocate(size_t n, const void* hint);
}
template std::_Vector_base<NInventory::CItem, std::allocator<NInventory::CItem> >::_Vector_base(size_t, const std::allocator<NInventory::CItem>&);
