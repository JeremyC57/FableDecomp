// std::fill<CGraphicInfo*, CGraphicInfo>(first, last, value) -- assign value to every graphic info record of [first, last)
// Leaf: ??$fill@PAVCGraphicInfo@@V1@@std@@YIXPAVCGraphicInfo@@0ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009FFF90, oracle length 40 bytes, __fastcall (first in ecx, last in edx, the value
//   reference on the stack), `ret 4`.
// Retail bytes:  cmp ecx,edx ; je E ; mov eax,[value] ; push esi ; L: (copy 44 bytes from [eax] to [ecx]) ; add ecx,0x2c ; cmp ecx,edx ; jne L ; pop esi ; E: ret 4
// Identity (Ego_r.pdb / FableWin.pdb ??$fill@PAVCGraphicInfo@@V1@@std@@YIXPAVCGraphicInfo@@0ABV1@@Z): the vector<CGraphicInfo>
//   fill-insert helper; its caller vector<CGraphicInfo>::_M_fill_insert 0x00A01290 spells it and emits the same pick-any copy.
// Shape: STLport 4.6 _algobase.h generic fill, kept out of line as a __fastcall COMDAT (stlport/fable_containers.h
//   FABLE_RETAIL_STLP_FILL_NOINLINE), over the 44-byte Ego_r.pdb CGraphicInfo of engine/CGraphicInfo.h (implicit assignment = the
//   block copy). Explicitly instantiated: the template COMDAT is this row's pick-any home, comdat_cmp IDENTICAL to 0x00A01290's copy.
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_CGRAPHICDATABANK_SURFACECOMPOSITION
#include "stlport/fable_containers.h"
#include "engine/CGraphicInfo.h"
template void __fastcall std::fill<CGraphicInfo*, CGraphicInfo>(CGraphicInfo*, CGraphicInfo*, const CGraphicInfo&);
