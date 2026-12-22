// CArray<float>::CArray(unsigned int, const float&) -- the vector<float> fill constructor
// Leaf: ??0?$CArray@M@@QAE@IABM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453210.
// Identity: FableWin.pdb has the name (definition_manager.obj, the same two arguments, the same single call); the row stands in that compiland in retail too.
// Callee: std::vector<float>::vector(size_type, const float&, const allocator<float>&) 0x004516E7, not reconstructed yet: declared only.
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_FILL_OUTOFLINE
#include "engine/CArray.h"

template CArray<float>::CArray(unsigned int, const float&);
