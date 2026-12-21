// std::__uninitialized_fill_n(COptimisedBone* first, unsigned int n, const COptimisedBone& x, const __false_type&) -- copy-construct n optimiser bone records into raw storage at first and return first + n
// Leaf: ??$__uninitialized_fill_n@PAVCOptimisedBone@QuadricOptimiserInternals@@IV12@@std@@YIPAVCOptimisedBone@QuadricOptimiserInternals@@PAV12@IABV12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD1700, 60 bytes, __fastcall (first ecx, n edx; x and the empty tag on the stack, `ret 8`).
// Callers: one caller, 0x00AD6016 (the vector's insert-grow 0x00AD5F80, landed).
// Element: Ego_r.pdb COptimisedBone (0x10 bytes): CCharString BoneName +0x0, long Parent +0x4, bool Remapped +0x8, long NewIndex +0xC;
//   implicit memberwise copy constructor (the CCharString member through its out-of-line copy constructor 0x0099EC30).
// Label: catalog "vector<unsigned __int64>::_Ufill" is propagated across the byte-identical-shaped STLport helpers.
// Shape: STLport 4.6 __uninitialized_fill_n verbatim (`for (; __n > 0; --__n, ++__cur) _Construct(&*__cur, __x);`, unsigned
//   n so `jbe`), the placement new keeping its null test (`test esi,esi ; je`).
// Port (B_STDAUX_2): the row-local CCharString / COptimisedBone (global namespace) / namespace std models are gone. The element is the
//   PDB QuadricOptimiserInternals::COptimisedBone of engine/COptimisedBone.h, as the caller 0x00AD5F80 binds it
//   (??$__uninitialized_fill_n@PAVCOptimisedBone@QuadricOptimiserInternals@@IV12@@std@@YIPAVCOptimisedBone@QuadricOptimiserInternals@@PAV12@IABV12@ABU__false_type@0@@Z).
//   One explicit instantiation under the caller's opt-ins; FABLE_STLP_OUTOFLINE_UNINIT_FILL_N gives the template its out-of-line
//   __fastcall form (the caller's /Gr TU convention, YI in the bound spelling) without a per-row /Gr flag. Pick-any, comdat_cmp
//   IDENTICAL to the caller's copy.
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#include "engine/COptimisedBone.h"
#include "stlport/fable_containers.h"
typedef QuadricOptimiserInternals::COptimisedBone TOptimisedBone;

template TOptimisedBone* FABLE_FASTCALL std::__uninitialized_fill_n<TOptimisedBone*, unsigned int, TOptimisedBone>(TOptimisedBone*, unsigned int,
    const TOptimisedBone&, const std::__false_type&);
