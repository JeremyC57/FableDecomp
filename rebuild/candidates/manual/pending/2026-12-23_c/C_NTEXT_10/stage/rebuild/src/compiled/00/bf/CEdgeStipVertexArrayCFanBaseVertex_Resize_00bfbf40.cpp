// CEdgeStipVertexArray<CFanBaseVertex>::Resize(long, CMovableResource*) -- reallocate and preserve the common prefix
// Retail 00BFBF40, 185 bytes after proven overcapture trimming. Original chunk span retained.
// Layout: engine/CEdgeStipVertexArray.h (Data +0, Count +4; the body of Resize, one for the four rows of this family) and engine/CPatchTesselationEdgeStrip.h (the vertex structs).
// AllocateVirtual 00BD9AF0, FreeVirtual 00BD9B90. Global01436EA8 renderer native MemoryManager+6B0.
// Leaf: ?Resize@?$CEdgeStipVertexArray@UCFanBaseVertex@CPatchTesselationEdgeStrip@@@@QAE_NJPAVCMovableResource@@@Z
#define FABLE_RETAIL_CEDGESTIPVERTEXARRAY_ACCESSORS
#define FABLE_RETAIL_CEDGESTIPVERTEXARRAY_RESIZE
#define FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_ACCESSORS
#include "engine/CPatchTesselationEdgeStrip.h"

template bool CEdgeStipVertexArray<CPatchTesselationEdgeStrip::CFanBaseVertex>::Resize(long, CMovableResource*);
