// std::uninitialized_fill_n for QuadricOptimiserInternals::COptimisedFace -- STLport 4.6
// Leaf: ??$uninitialized_fill_n@PAVCOptimisedFace@QuadricOptimiserInternals@@IV12@@std@@YIPAVCOptimisedFace@QuadricOptimiserInternals@@PAV12@IABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD1A00, oracle length 42 bytes.
// Retail bytes:  test edx,edx ; push esi ; mov esi,ecx ; jbe E ; push edi ; mov edi,edx ; L: test esi,esi ; je S ; push [value] ; mov ecx,esi ; call COptimisedFace::COptimisedFace(const CElement72_00ad0100&) ; S: add esi,0x48 ; dec edi ; jne L ; pop edi ; E: mov eax,esi ; pop esi ; ret 4
// Retail std::vector helper (Dinkumware `_Uninit_fill_n`, __fastcall: first in ecx, count in edx,
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type (draft, not compiled).
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"
template QuadricOptimiserInternals::COptimisedFace* __fastcall std::uninitialized_fill_n(QuadricOptimiserInternals::COptimisedFace*, unsigned int, const QuadricOptimiserInternals::COptimisedFace&);
