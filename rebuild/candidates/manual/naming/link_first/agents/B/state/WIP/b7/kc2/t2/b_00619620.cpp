// GFSerialiseVectorBinaryIn<CHeroLogBook::CHeroLogBookEntry::ECategory>(CMemoryDataInputStream& is, std::vector<ECategory>& vec) -- read the element count, resize the vector, read every element
// Leaf: ??$GFSerialiseVectorBinaryIn@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$allocator@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00619620, 140 bytes, `ret` (__fastcall: stream in ecx, vector in edx).
// Name: FableWin.pdb (one PDB). Its only caller is CPersistContext::TransferVector<ECategory> 0x00619890; both callees are ECategory instances.
//   Until 2026-12-23 the row stood on the <long> instance, which is 0x00466AA7.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (count slow path), std::vector<ECategory>::resize(n, const T&) 0x00619000,
//   CPersistTraits<ECategory>::TransferBinaryIn 0x006148A0.
// Body: the shared template of engine/CPersistTraits.h. Speed TU, no pragma.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CHeroLogBook.h"
#include "engine/CPersistTraits.h"

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn<CHeroLogBook::CHeroLogBookEntry::ECategory>(CMemoryDataInputStream& is, std::vector<CHeroLogBook::CHeroLogBookEntry::ECategory, std::allocator<CHeroLogBook::CHeroLogBookEntry::ECategory> >& vec);
