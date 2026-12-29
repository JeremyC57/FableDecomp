// public: void __thiscall CArray<CTVertexLandscapeBackground>::push_back(void) -- appends a vertex whose fields are not written
// Leaf: ?push_back@?$CArray@VCTVertexLandscapeBackground@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BE4400, 16 bytes; unreferenced in retail (no call, no data).
// Name: FableWin.pdb and Ego_d.pdb. CArray's push_back(const T&) expands here, so the row calls the one of std::vector, 0x00BE4380.
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CLANDSCAPEPATCHTESSELATOR
#define FABLE_RETAIL_LANDSCAPE_BUILD_DEFAULT_SECTION_PASS28
#include "engine/CLandscapePatchTesselator.h"

template void CArray<CTVertexLandscapeBackground>::push_back();
