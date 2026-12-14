// std::vector<NGraphicAppearance::CMeshInfo>::reserve(unsigned int n) -- STLport: grow the mesh-info storage to n slots when the capacity is smaller (copy into a fresh block, free the old one)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C46C0, length 209 bytes, `ret 4` (thiscall: n).
// Callees: malloc @ 0x00BFEA0E, free @ 0x00BFEA14, __uninitialized_copy(const CMeshInfo*, const CMeshInfo*, CMeshInfo*,
// const __false_type&) @ 0x004C2AD0 (__fastcall /Gr; the catalog "_Uninit_copy<...unsigned_int...>").
// Label: the catalog "VectorReserve" is behavioural; the landed CTCGraphicAppearance::GetAllMeshes 0x004BD420 /
// GetAllHelperPointNames 0x004BDA30 / HasDummyObject 0x004BE2C0 call it as vector<CMeshInfo>::reserve (16 callers).
// Element (Ego_r.pdb): NGraphicAppearance::CMeshInfo { long Index; float SizeX; uchar PrimaryMesh:1; } -- 12 bytes
// (the `imul 2AAAAAABh ; sar edx,1` divides by 12).
// Shape: STLport 4.x reserve with _M_allocate_and_copy and _M_clear inlined: `if (capacity() < n) { old = size();
// tmp = start ? (allocate(n), __uninitialized_copy(start, finish, tmp, __false_type()), free(start)) : allocate(n);
// _M_set(tmp, tmp + old, tmp + n); }`. The empty __false_type temporary is homed over the live `n` argument slot
// (`lea edx,[esp+18h]`), which VC7.1 does only when the copy body is defined out of line in the TU (stand-in below).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU stand-in for the out-of-line copy 0x004C2AD0 (its body: placement copy with the null test).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/004c46c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?reserve@?$vector@VCMeshInfo@NGraphicAppearance@@V?$allocator@VCMeshInfo@NGraphicAppearance@@@std@@@std@@QAEXI@Z
// Flags: /O2 /Oy /W3 
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_RESERVE
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_ALLOCATE_AND_COPY
#define FABLE_RETAIL_STLP_VECTOR_RESERVE_CONST_SOURCE_PASS33
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/NGraphicAppearance_CMeshInfo.h"
#include "stlport/fable_containers.h"
namespace std { template void vector<NGraphicAppearance::CMeshInfo>::reserve(unsigned int); }
