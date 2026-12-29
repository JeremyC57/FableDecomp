// CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterFanBaseVertex>::Resize(long count, CMovableResource* resource) -- reallocate the vertex array from the landscape memory manager, keeping the common prefix
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFC140, length 185 bytes.
// Leaf: ?Resize@?$CEdgeStipVertexArray@UCWaterFanBaseVertex@CPatchTesselationEdgeStrip@@@@QAE_NJPAVCMovableResource@@@Z
// Callees: CEngineLandscapeMemoryManager AllocVirtual @ 0x00BD9AF0 (thiscall, size + owning resource),
// FreeVirtual @ 0x00BD9B90 (thiscall); the renderer global @ 0x01436EA8 holds the native memory manager at +0x6B0.
// Label correction: the manifest calls this the CPatchTesselationEdgeStrip::CVertex instantiation, but the
// element stride is 0x38 = 56 bytes, which is the PDB CWaterFanBaseVertex (Z, float ShoreLookUpArray[12],
// VertexBufferIndex; 56 bytes) -- CVertex is 20 bytes (its Resize is landed at 0x00BFBE40), CWaterVertex
// 60 (0x00BFC040), CFanBaseVertex 16 (0x00BFBF40). This is the fourth member of the same family, so the
// body is the one of the four instances, engine/CEdgeStipVertexArray.h, with the 56-byte element.
// Shape: same as 0x00BFC040 -- the `count < Count ? count : Count` select (`cmp ; mov ; jl ; mov`), the
// manager loaded into a named local before the alloc, a `rep movsd/movsb` memcpy under `copied > 0`, the
// old block freed through a fresh global read, Count and Data stored after the free; count == 0 frees and
// zeroes both members.
#define FABLE_RETAIL_CEDGESTIPVERTEXARRAY_ACCESSORS
#define FABLE_RETAIL_CEDGESTIPVERTEXARRAY_RESIZE
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_ACCESSORS
#include "engine/CPatchTesselationEdgeStrip.h"

template bool CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CWaterFanBaseVertex>::Resize(long, CMovableResource*);
