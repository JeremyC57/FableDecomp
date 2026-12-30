// std::vector<EHeroAbility>::vector(unsigned int n) -- STLport sized constructor: allocate n slots through the _Vector_base constructor and fill them with value-initialised (zero) abilities
// Leaf: ??0?$vector@W4EHeroAbility@@V?$allocator@W4EHeroAbility@@@std@@@std@@QAE@I@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F8EC0, 47 bytes, `ret 4`; caller 0x005EF308 (CTCInventoryAbilities TU).
// Callees: _Vector_base(size_t, const allocator&) 0x005F8828 (out of line; same-TU body below), uninitialized_fill_n(first,
//   n, x) 0x005F8220 (landed `_Fill_n<unsigned long*,...>`: the 3-argument front end with the placement-new null test, so
//   the element is a non-POD-for-traits 4-byte type -- an enum such as EHeroAbility; `long` takes STLport's POD path).
// Label correction: the catalog `std_Vector_ConstructN_4Byte` is behavioural; the body is STLport
//   `explicit vector(size_type n) : _Vector_base(n, allocator_type()) { _M_finish = uninitialized_fill_n(_M_start, n, _Tp()); }`.
// Shape: size TU (`#pragma optimize("s", on)`; VC7.1 gives this function its frame by itself, the frameless _Vector_base callee is
//   then right as well, `leave`); the `_Tp()` zero is the one
//   frame word (`and dword ptr [ebp-4],0`). The empty allocator temporary is homed in the high byte of n's still-live
//   slot (`lea eax,[ebp+0Bh]`) only when the _Vector_base constructor has a visible body in STLport's
//   real form (the allocator copied into the `_STLP_alloc_proxy` end-of-storage member, never written); with only a
//   declaration VC7.1 gives the temporary its own frame word (48 v 47).
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/EHeroAbility.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template std::vector<EHeroAbility>::vector(unsigned int);
