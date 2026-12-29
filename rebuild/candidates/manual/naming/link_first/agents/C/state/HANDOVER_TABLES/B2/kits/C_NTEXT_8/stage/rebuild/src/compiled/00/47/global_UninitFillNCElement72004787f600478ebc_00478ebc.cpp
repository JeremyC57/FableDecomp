// std::uninitialized_fill_n(CAbilityTrackLevelDef* __first, unsigned int __n, const CAbilityTrackLevelDef& __x) -- construct n copies of x in raw slots, return the end
// Leaf: ??$uninitialized_fill_n@PAVCAbilityTrackLevelDef@@IV1@@std@@YIPAVCAbilityTrackLevelDef@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00478EBC, 38 bytes, `__fastcall` (first ecx, n edx, x on the stack), `ret 4` (size-optimised module).
// Callee: CAbilityTrackLevelDef's copy constructor 0x004787F6; 72-byte stride = sizeof(CAbilityTrackLevelDef).
// Shape: as the landed row 0x0046C16A: STLport `return __uninitialized_fill_n(__first, __n, __x, __false_type());` with the loop inline.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_COPY_CTOR_DECL
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAbilityTrackLevelDef.h"
#pragma optimize("s", on)
template CAbilityTrackLevelDef* FABLE_FASTCALL std::uninitialized_fill_n<CAbilityTrackLevelDef*, unsigned int, CAbilityTrackLevelDef>(CAbilityTrackLevelDef*, unsigned int, const CAbilityTrackLevelDef&);
