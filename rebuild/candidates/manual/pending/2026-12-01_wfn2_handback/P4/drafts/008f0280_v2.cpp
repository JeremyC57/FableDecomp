// std::__uninitialized_copy(Coin* first, Coin* last, Coin* result, const __false_type&) -- placement-copy [first, last) to result
// Leaf: ??$__uninitialized_copy@PAVCoin@@PAV1@@std@@YIPAVCoin@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F0280, oracle length 46 bytes, __fastcall (first ecx, last edx; result and the tag on
//   the stack), `ret 8`, the end of the constructed range in eax.
// Identity (WN2D, 2026-12-01, wfn2 pool 4): STLport 4.6 `__uninitialized_copy(.., __false_type)` for vector<Coin>, the spelling the landed
//   _M_insert_overflow 0x008F0450 binds here (its remainder copy); the element is Ego_r.pdb Coin (engine/Coin.h, 0x3C bytes), copied by
//   the out-of-line ??0Coin@@QAE@ABV0@@Z 0x008EFF40. Replaces the made-up UninitCopy_CElement60_008eff40_008f0280 / CElement60_008eff40
//   stand-ins (one of 21 generated bodies). Form: the shared STLport header's template + an explicit instantiation (as the landed 0x0084ECD0 instantiates its own).
// Shape: the placement new's null test is the `test edi,edi`; increment order `add esi ; add edi`.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DVECTOR
#include "engine/Coin.h"
// STLport 4.6 (stlport/fable_containers.h, namespace std): the __false_type dispatch tag, _Construct and the non-POD
//   __uninitialized_copy kept out of line as a __fastcall COMDAT (FABLE_STLP_OUTOFLINE_UNINIT_COPY), instantiated here for Coin*.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
template Coin* std::__uninitialized_copy(Coin*, Coin*, Coin*, const std::__false_type&);
