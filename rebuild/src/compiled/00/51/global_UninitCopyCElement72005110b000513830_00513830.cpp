// std::__uninitialized_copy<CMapInfo*, CMapInfo*>(first, last, result, const __false_type&) -- placement-copy [first, last) to result
//   (72-byte CMapInfo elements, copy ctor @ 0x005110B0)
// Leaf: ??$__uninitialized_copy@PAVCMapInfo@@PAV1@@std@@YIPAVCMapInfo@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00513830, 46 bytes, __fastcall (first ecx, last edx; result and the tag reference
//   on the stack, `ret 8`).
// Retail bytes:  push ebx ; push esi ; mov ebx,edx ; mov esi,ecx ; cmp esi,ebx ; push edi ; mov edi,[esp+10h] ; je E ; L: test edi,edi ;
//   je S ; push esi ; mov ecx,edi ; call 0x005110B0 ; S: add esi,72 ; add edi,72 ; cmp esi,ebx ; jne L ; E: mov eax,edi ; pop edi ;
//   pop esi ; pop ebx ; ret 8
// wfr3 C04 (u18): was the stand-in free function ?UninitCopy_CElement72_005110b0_00513830@@ over a local 72-byte element model.
//   Identity: the element copy ctor 0x005110B0 is Ego_r.pdb ??0CMapInfo@@QAE@ABV0@@Z (the landed 0x005110B0 self; sizeof CMapInfo 72),
//   and this function's std spelling is the one the landed caller 0x00519CD0 already binds (tracker spelling of 0x00513830).
//   Shape: the header's STLport __uninitialized_copy kept out of line (FABLE_STLP_OUTOFLINE_UNINIT_COPY), explicitly instantiated,
//   over engine/CMapInfo.h's out-of-line copy constructor (FABLE_RETAIL_CMAPINFO_LOADBINARY), as the landed 0x0086D4A0.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CMAPINFO_LOADBINARY
#include "engine/CMapInfo.h"
template CMapInfo* __fastcall std::__uninitialized_copy<CMapInfo*, CMapInfo*>(CMapInfo*, CMapInfo*, CMapInfo*, const std::__false_type&);
