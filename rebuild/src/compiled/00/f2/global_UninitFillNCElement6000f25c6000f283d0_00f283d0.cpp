// std::uninitialized_fill_n<CArenaWaveDef*, unsigned int, CArenaWaveDef>(first, n, x) -- placement-copy n copies of x from first (60-byte
//   elements, copy ctor @ 0x00F25C60), return the advanced pointer
// Leaf: ??$uninitialized_fill_n@PAVCArenaWaveDef@@IV1@@std@@YIPAVCArenaWaveDef@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F283D0, oracle length 42 bytes, __fastcall (first in ecx, n in edx, the value
//   reference on the stack, `ret 4`).
// Retail bytes:  test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push edi ; mov edi,edx ; L: test esi,esi ; je S ; push [value] ; mov ecx,esi ; call CArenaWaveDef::CArenaWaveDef(const CArenaWaveDef&) ; S: add esi,0x3c ; dec edi ; jne L ; pop edi ; E: mov eax,esi ; pop esi ; ret 4
// wfr3 C02 (u15): was the stand-in free function ?UninitFillN_CElement60_00f25c60_00f283d0@@... over a local 60-byte CElement60 with an
//   out-of-line copy ctor. Identity: the copy ctor 0x00F25C60 is Ego_r.pdb ??0CArenaWaveDef@@QAE@ABV0@@Z (the landed 0x00F25C60 self,
//   declared by engine/CArenaWaveDef.h; sizeof 0x3C = the stride), and this helper's std spelling is the one the landed vector code
//   already binds (0x00F281E0, the tracker spelling of 0x00F283D0). Shape: the header's STLport uninitialized_fill_n, the out-of-line
//   __fastcall COMDAT form (FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE, as 0x00AD7B90), explicitly instantiated; the inline
//   non-POD __uninitialized_fill_n loop is its body.
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CArenaWaveDef.h"
template CArenaWaveDef* __fastcall std::uninitialized_fill_n<CArenaWaveDef*, unsigned int, CArenaWaveDef>(CArenaWaveDef*, unsigned int, const CArenaWaveDef&);
