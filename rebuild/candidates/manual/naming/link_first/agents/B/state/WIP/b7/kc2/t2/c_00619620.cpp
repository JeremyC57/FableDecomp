// GFSerialiseVectorBinaryIn<CHeroLogBook::CHeroLogBookEntry::ECategory>(CMemoryDataInputStream& is, std::vector<ECategory>& vec) -- read the element count, resize the vector, read every element
// Leaf: ??$GFSerialiseVectorBinaryIn@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$allocator@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00619620, 140 bytes, `ret` (__fastcall: stream in ecx, vector in edx).
// Name: FableWin.pdb (one PDB). Its only caller is CPersistContext::TransferVector<ECategory> 0x00619890; both callees are ECategory instances.
//   Until 2026-12-23 the row stood on the <long> instance, which is 0x00466AA7.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (count slow path), std::vector<ECategory>::resize(n, const T&) 0x00619000,
//   CPersistTraits<ECategory>::TransferBinaryIn 0x006148A0.
// Body: the template as in the landed <unsigned __int64> instance 0x00619130 of this unit; the traits object stands in an inner block, so it shares
//   the frame word of the count and of resize's default value (engine/CPersistTraits.h's body, with the object first, gives 144 bytes). Speed TU.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CHeroLogBook.h"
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
template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<CHeroLogBook::CHeroLogBookEntry::ECategory>(CMemoryDataInputStream& is, std::vector<CHeroLogBook::CHeroLogBookEntry::ECategory, std::allocator<CHeroLogBook::CHeroLogBookEntry::ECategory> >& vec);
