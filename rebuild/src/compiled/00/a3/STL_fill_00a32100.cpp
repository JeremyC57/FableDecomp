// std::fill<C3DGeneratorObject*, C3DGeneratorObject>(first, last, val) -- assign val to every generator object of [first, last)
// Leaf: ??$fill@PAVC3DGeneratorObject@@V1@@std@@YIXPAVC3DGeneratorObject@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A32100, 73 bytes, `ret 4` (__fastcall: first in ecx, last in edx, val on
//   the stack).
// Identity (FableWin.pdb ??$fill@PAVC3DGeneratorObject@@V1@@std@@YIXPAVC3DGeneratorObject@@0ABV1@@Z): the vector<C3DGeneratorObject>
//   fill-insert helper (C3DMeshStats::MeshGenerators); its caller vector<C3DGeneratorObject>::_M_fill_insert 0x00A33F80 spells it
//   and emits the same pick-any copy. Callee: CCharString::operator=(const CCharString&) 0x0099EFB0.
// Element: C3DGeneratorObject (64 bytes, engine/C3DGeneratorObject.h); its implicit assignment block-copies the 13 leading POD
//   dwords (`rep movsd`), calls the string assignment, then copies BankIndex and UseLocalOrigin.
// Shape: STLport 4.6 `for (; first != last; ++first) *first = val;` out of line as a __fastcall COMDAT (stlport/fable_containers.h
//   FABLE_RETAIL_STLP_FILL_NOINLINE). Explicitly instantiated: this row's pick-any home, comdat_cmp IDENTICAL to 0x00A33F80's copy
//   (as is the implicit ??4C3DGeneratorObject both emit).
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_containers.h"
#include "engine/C3DGeneratorObject.h"
template void __fastcall std::fill<C3DGeneratorObject*, C3DGeneratorObject>(C3DGeneratorObject*, C3DGeneratorObject*, const C3DGeneratorObject&);
