// std::__uninitialized_copy<NThingMap::CThingMapCell*, NThingMap::CThingMapCell*>(CThingMapCell* first, CThingMapCell* last, CThingMapCell* result, const __false_type&) -- STLport placement copy of [first, last) to result for an element without a __type_traits specialisation; returns the advanced destination
// Leaf: ??$__uninitialized_copy@PAVCThingMapCell@NThingMap@@PAV12@@std@@YIPAVCThingMapCell@NThingMap@@PAV12@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// Name (agentDEF62 2026-12-09, run vec; was the made-up ?UninitCopy_0085dbd0@@YIPAUSElement@@PBU1@0PAU1@UCRetailAllocator@@@Z, a 4-byte
//   POD model; 0x0085E6C0 binds it under the placeholder __uninitialized_copy<CUnprovenEnum4_0085dc30*>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085DBD0, 38 bytes, __fastcall (first ecx, last edx; result and the empty __false_type reference on
//   the stack, `ret 8`); each copy is a placement new (null test on the placement address); speed TU (the loop head is padded).
// Model (agentDEF62 2026-12-09, run vec, H61-1): one retail unit, the shared STLport 4.6 vector (stlport/fable_containers.h,
//   FABLE_RETAIL_STLP_VECTOR) over engine/NThingMap_CThingMap.h's NThingMap::CThingMapCell (Ego_r.pdb, 4 bytes, CMapwhoNode* PFirstNode).
//   The opt-ins are the NF68 set of the landed 0x00AD85D0 vector<COptimisedVertex>::_M_fill_insert unit, less its out-of-line
//   __copy_backward (this unit expands the counted copy-backward loop inside _M_fill_insert, 0x0085E736..0x0085E742): fill
//   (FABLE_RETAIL_STLP_FILL_NOINLINE, 0x0085D6C0), uninitialized_fill_n (FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE, 0x0085DC30) and
//   __uninitialized_copy (FABLE_STLP_OUTOFLINE_UNINIT_COPY, 0x0085DBD0) are the __fastcall COMDATs retail calls; _M_insert_overflow
//   0x0085E2F0 is its own landed row (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY).
// Flags: /Gr, as the landed /Gr vector unit 0x00770990: every free STLport helper of this unit is __fastcall in retail (0x0085D6C0,
//   0x0085DC30, 0x0085DBD0, ecx / edx), and only under /Gr does VC7.1 expand the (then __fastcall) inline __copy_backward_ptrs into
//   _M_fill_insert as retail does (without /Gr it stays an out-of-line cdecl call: 253 v 272 bytes, evidence/PROBE_GR.txt).
// Element evidence: the landed resize 0x0085E8D0 (vector<NThingMap::CThingMapCell>::resize, CThingMap::InitMapwhoLevels resizes the
//   Cells rows; Ego_r.pdb CThingMap +0x14 vector<vector<NThingMap::CThingMapCell> > Cells) binds 0x0085E6C0 as
//   vector<NThingMap::CThingMapCell>::_M_fill_insert; every call site of 0x0085E6C0 (0x0085D280 in InitMapwhoLevels, the resize
//   0x0085E912, the insert(pos, n, x) tail jump 0x0085E830) is that vector; 0x0085D6C0 / 0x0085DC30 / 0x0085DBD0 are called only
//   from 0x0085E6C0 (0x0085E74D / 0x0085E7A7, 0x0085E766, 0x0085E718 / 0x0085E786); the landed overflow 0x0085E2F0's self is
//   already vector<NThingMap::CThingMapCell>::_M_insert_overflow. Retail has no ICF, so each address is that one instance.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/NThingMap_CThingMap.h"

typedef NThingMap::CThingMapCell CThingMapCell;

template CThingMapCell* __fastcall std::__uninitialized_copy<CThingMapCell*, CThingMapCell*>(CThingMapCell*, CThingMapCell*, CThingMapCell*, const std::__false_type&);
