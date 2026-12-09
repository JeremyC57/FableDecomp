// std::vector<NThingMap::CThingMapCell>::_M_fill_insert(CThingMapCell* position, unsigned int n, const CThingMapCell& x) -- STLport fill-insert of n copies at position: shift in place when the capacity suffices (x copied first), else grow through _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@QAEXPAVCThingMapCell@NThingMap@@IABV34@@Z
// Flags: /O2 /Oy /W3 /Gr
// Name (agentDEF62 2026-12-09, run vec; was the placeholder vector<CUnprovenEnum4_0085dc30>::_M_fill_insert): the spelling its binder
//   0x0085E8D0 already binds.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085E6C0, 272 bytes, thiscall, `ret 0Ch`; x_copy lives in the dead x slot.
// Callees: __uninitialized_copy 0x0085DBD0 (twice), fill 0x0085D6C0 (twice), uninitialized_fill_n 0x0085DC30, _M_insert_overflow 0x0085E2F0.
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

template void std::vector<CThingMapCell>::_M_fill_insert(CThingMapCell*, unsigned int, const CThingMapCell&);
