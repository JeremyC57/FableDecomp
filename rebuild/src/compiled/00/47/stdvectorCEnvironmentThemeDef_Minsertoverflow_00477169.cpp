// std::vector<CEnvironmentThemeDef>::_M_insert_overflow(CEnvironmentThemeDef* position, const CEnvironmentThemeDef& x, const __false_type&, unsigned int fillLength, bool atEnd) -- STLport growth path: allocate size + max(size, n) slots, copy-construct the prefix, the n copies of x and (unless at the end) the suffix, then release the old block
// Leaf: ?_M_insert_overflow@?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@IAEXPAVCEnvironmentThemeDef@@ABV3@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00477169, 244 bytes, thiscall `ret 14h` (position, x, the tag, fillLength, atEnd).
// Identity: stride 0xC4 with the element copy constructor 0x0047318D (landed); the old block is released through
//   vector::_M_clear 0x00473023 (destroy [start, finish) then free). Single caller 0x0047715A
//   (push_back / insert). The catalog label "CEnvironmentThemeDef_vector_Reallocate" is behavioural; the shape is the landed
//   vector<CDialogueLayerDef>::_M_insert_overflow 0x00472D79 with a 0xC4-byte element (signed `idiv` count).
// Callees: malloc 0x00BFEA0E, CEnvironmentThemeDef(const CEnvironmentThemeDef&) 0x0047318D, vector::_M_clear 0x00473023.
// Model: STLport 4.x `_M_insert_overflow(.., const __false_type&, ..)` with allocate, max (const references: the old
//   size homed in [ebp-4], which then holds the new start), __uninitialized_copy / __uninitialized_fill_n and the
//   null-checked placement `_Construct` inlined; _M_clear stays out of line. CEnvironmentThemeDef (vtable 0x01236244, retail sizeof 0xC4)
//   comes from engine/CEnvironmentThemeDef.h: the 0x3C-byte CParentDefClassBase then TimeOfDay +0x3C .. WaterReflectionOffset +0xC0 (Ego_r.pdb, 4 bytes smaller in retail).
// Shape: size TU with a frame pointer (`optimize("y", off)` + `("s", on)`; `and dword ptr [ebp-4],0` for the null block).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTTHEMEDEF_COPY_DECL
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#include "stlport/fable_containers.h"
#include "engine/CEnvironmentThemeDef.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
template void std::vector<CEnvironmentThemeDef>::_M_insert_overflow(CEnvironmentThemeDef*, const CEnvironmentThemeDef&, const std::__false_type&, unsigned int, bool);
