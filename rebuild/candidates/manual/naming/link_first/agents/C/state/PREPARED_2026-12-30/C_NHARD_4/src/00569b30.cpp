// GFSerialiseVectorBinaryIn<int>(CMemoryDataInputStream& stream, std::vector<int>& out) -- read the element count, resize the vector, then read every element in place through its persist traits
// Leaf: ??$GFSerialiseVectorBinaryIn@H@@YIXAAVCMemoryDataInputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569B30, 140 bytes, `__fastcall` (stream in ecx, vector in edx), plain `ret`; a speed TU (no frame pointer, the `push ecx` word holds the count).
// Identity (proven): Ego_r.pdb and FableWin.pdb name this instance; its only caller is CPersistContext::TransferVector<int> 0x00569F20 (key "ActivitiesVec").
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the count read's slow path), vector<int>::resize(size_type, const int&) 0x005697C0,
//   CPersistTraits<int>::TransferBinaryIn 0x004B85D0.
// Shape: the shared template body in engine/CPersistTraits.h (opt-in FABLE_RETAIL_GFSERIALISEVECTORBINARYIN): the inline ReadSLONG of the count, STLport's inline
//   resize(n) { resize(n, int()); }, then traits.TransferBinaryIn(stream, out[i]) for each element; this row is the explicit instantiation for int.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_INT_BINARYIN
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistTraits.h"
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<int>(CMemoryDataInputStream& is, std::vector<int, std::allocator<int> >& vec);
