// GFSerialiseVectorBinaryIn<unsigned __int64>(CMemoryDataInputStream& is, std::vector<unsigned __int64>& vec) -- read the element count, resize the vector with zeros, then read every element
// Leaf: ??$GFSerialiseVectorBinaryIn@_K@@YIXAAVCMemoryDataInputStream@@AAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619130, 148 bytes, __fastcall (stream in ecx, vector in edx), plain `ret`.
// Identity: in the PDB name sets (Ego_r.pdb, FableWin.pdb). Its one caller is CPersistContext::TransferVector<unsigned __int64> 0x006192F0.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the slow arm of the inline count read), vector<unsigned __int64>::resize(n, x) 0x00618EF0,
//   CPersistTraits<unsigned __int64>::TransferBinaryIn 0x0044B890.
// Shape: the traits object is declared in a block after the resize: retail's 8-byte frame holds the count word, the zero `_Tp()` temporary and the
//   traits object in the same slot (declared first, as in the shared body of engine/CPersistTraits.h, the frame is 16 bytes). Speed TU, no pragma.
// Naming (GEN5, 2026-12-21, hand kit 1): the self was the stand-in ??$GFSerialiseVectorBinaryIn@_K@@YIXAAUCMemoryDataInputStreamReader@@AAV?$CRetailVector@_K@@@Z.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"

template <class T>
void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream& is, std::vector<T>& vec)
{
    long count = is.ReadSLONG();
    vec.resize(count);
    {
        CPersistTraits<T> traits;
        for (long i = 0; i < count; ++i)
            traits.TransferBinaryIn(is, vec[i]);
    }
}
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<unsigned __int64>(CMemoryDataInputStream& is, std::vector<unsigned __int64>& vec);
