// std::__copy_ptrs<const NInventory::CItem*, NInventory::CItem*>(first, last, result, const __false_type&) -- STLport 4.6 _algobase.h:
//   a pointer range whose element has a non-trivial assignment goes to __copy(first, last, result, random_access_iterator_tag(), (int*)0)
// Leaf: ??$__copy_ptrs@PBVCItem@NInventory@@PAV12@@std@@YIPAVCItem@NInventory@@PBV12@0PAV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C1474, 21 bytes, __fastcall (first in ecx, last in edx passed through; result and the tag
//   reference on the stack, `ret 8`); frame-pointer size TU: the new random_access_iterator_tag temporary homed at `[ebp+0Bh]` (the dead
//   high byte of the tag argument's slot).
// Retail bytes:  push ebp ; mov ebp,esp ; push 0 ; lea eax,[ebp+0Bh] ; push eax ; push [ebp+8] ; call 0x005C132C ; pop ebp ; ret 8
// Identity (template structure; no PDB set carries a __copy_ptrs / __copy_aux spelling for this element): of the two STLport helpers with
//   this signature shape (`__copy_ptrs(..., const __false_type&)` and `__copy_aux(..., const __false_type&)`, both forwarding to __copy with
//   a random-access tag), the pointer-range copy() of stlport/fable_containers.h dispatches to __copy_ptrs, and the only CItem TU that calls
//   __copy (vector<NInventory::CItem>::operator= 0x005C1F42, landed) emits a __copy_ptrs<const CItem*, CItem*> COMDAT and no __copy_aux; the
//   landed out-of-line siblings of other elements (0x0046EFB8, 0x004EAF33, 0x004EBDB0 ...) carry the same __copy_ptrs spelling. Retail has no
//   reference to this address (an unreferenced COMDAT kept by the linker).
// Port (agent DEF44, 2026-12-07; DEF41 / DEF43 NAME_FIXES 005c132c / 005c1474): from the made-up
//   ?Forward_CForwarder_005c1474@CForwarder_005c1474@@QAEPAXPAX0@Z (a local class) onto stlport/fable_containers.h's __copy_ptrs kept out of
//   line as the __fastcall COMDAT (FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE, the 0x009F6890 opt-in) with __copy out of line
//   (FABLE_RETAIL_STLP_COPY_NOINLINE), explicitly instantiated on the shared NInventory::CItem. The made-up ?Helper@CForwarder_005c1474@@
//   call now binds __copy<const CItem*, CItem*, int> (0x005C132C's landed self; its pick-any copy here reads EQ).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/NInventory_CTCInventoryBase.h"
template NInventory::CItem* __fastcall std::__copy_ptrs<const NInventory::CItem*, NInventory::CItem*>(const NInventory::CItem*, const NInventory::CItem*, NInventory::CItem*, const std::__false_type&);
