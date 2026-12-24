// CPersistTraits<ESaveType>::TransferBinaryIn(CMemoryDataInputStream& stream, ESaveType& value) -- binary persist read of one 4-byte value through the inlined, range-checked stream read
// Leaf: ?TransferBinaryIn@?$CPersistTraits@W4ESaveType@CWorld@@@@QAEXAAVCMemoryDataInputStream@@AAW4ESaveType@CWorld@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AA270, 129 bytes, thiscall (traits `this` unused), `ret 8`.
// Identity (probable): only caller CPersistContext::Transfer<ESaveType> 0x004AB640 (bound ??$Transfer@W4ESaveType@@@CPersistContext@@QAEXPBDAAW4ESaveType@@ABW41@@Z; called from CWorld::Save/LoadGameStateInternal).
// Callees: CMemoryDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) 0x00993CA0 when the chunk runs out.
// Shape (family K077, representative 0x0040F8A0): the landed CPersistTraits<long>::TransferBinaryIn 0x0040FE60 verbatim as the
//   template member: a local filled by the inline Read (64-bit position check through an inline bool predicate, memcpy
//   from the chunk pointer +0xC, chunk length +0x14, position += size) and copied to the output.
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_NESTED_ESAVETYPE
#include "engine/CWorld.h"
template <class T> class CPersistTraits {
public:
    T DefaultVal;                                      // Ego_r.pdb (not touched here)
    void TransferBinaryIn(CMemoryDataInputStream& stream, T& value)
    {
        T number;
        stream.Read(&number, sizeof(number));
        value = number;
    }
};
template void CPersistTraits<CWorld::ESaveType>::TransferBinaryIn(CMemoryDataInputStream&, CWorld::ESaveType&);
