// GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, vector<NInventory::CItem>& out) -- read the count, resize the vector, then read every item in place
// Leaf: ??$GFSerialiseVectorBinaryIn@VCItem@NInventory@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005C2AD8, length 164 bytes (__fastcall stream, out).
// Callees: vector<CItem>::resize 0x005C2AA9, CItem traits TransferBinaryIn 0x005C19A3, CCountedPointer::ReleaseData 0x005C04BF (the
//   traits' DefaultVal), ReadWithSrcChunkOverflow 0x00993CA0.
// Model: engine/CMemoryDataInputStream.h + reader adapter. NInventory::CItem is a LOCAL model next to engine/CItem.h: the header
//   flattens the CCountedPointer<CPerItemData> member into two words, which cannot carry the pointer's ctor/dtor that retail runs.
// Shape: `#pragma optimize("s", on)`; the traits object holds a DefaultVal CItem (zeroed, destroyed at exit);
//   `out[i]` is `*(begin() + i)` and the loop is `out.resize(count); for (long i = 0; i < count; ++i) traits.TransferBinaryIn(...)`.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // 0x005C04BF; ~CCountedPointer is expanded
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL            // 0x005C2AA9
#include "stlport/fable_containers.h"
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: the leaf is byte- and relocation-identical without it (size mode keeps
//   its frame); it only framed end-of-TU template and compiler-generated copies (each copy checked in the T3 nf416 audit).
#pragma optimize("s", on)
#include "engine/CMemoryDataInputStream.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)

class CDataInputStream { friend struct CMemoryDataInputStreamReader;
    void ReadWithSrcChunkOverflow(unsigned char* buffer, long size);   // 0x00993CA0 (private: Ego_r ?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z)
};
struct CMemoryDataInputStreamReader : CMemoryDataInputStream {
    static FABLE_FORCEINLINE bool IsValidPosition(__int64 newPosition) { return newPosition >= 0 && newPosition <= 0x7fffffff; }
    FABLE_FORCEINLINE void Read(void* buffer, long size)
    {
        __int64 newPosition = (__int64)(unsigned long)(position + size);
        if (!IsValidPosition(newPosition))
            return;
        if (chunkLength >= size) {
            memcpy(buffer, (const void*)chunkBase, size);
            chunkBase += size;
            chunkLength -= size;
            position += size;
        }
        else
            ((CDataInputStream*)this)->ReadWithSrcChunkOverflow((unsigned char*)buffer, size);
    }
};
struct SCountBlock;
#include "engine/CCountedPointer.h"
namespace NInventory {
class CPerItemData;
class CItem { public:
    long ItemType;                                          // +0x00
    long NumberOfItems;                                     // +0x04
    CCountedPointer<CPerItemData> PPerItemData;             // +0x08
    long AverageBoughtPrice;                                // +0x10
    CItem() : ItemType(0), NumberOfItems(0), AverageBoughtPrice(0) { }
};
}
template <class T> class CPersistTraits {
public:
    T DefaultVal;
    CPersistTraits() : DefaultVal() { }
    void TransferBinaryIn(CMemoryDataInputStream& stream, T& out);               // 0x005C19A3
};
FABLE_FORCEINLINE void ReadCount(CMemoryDataInputStreamReader& stream, long* out)
{
    long value;
    stream.Read(&value, sizeof(value));
    *out = value;
}
template <class T>
void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& inStream, std::vector<T>& out)
{
    CMemoryDataInputStreamReader& stream = static_cast<CMemoryDataInputStreamReader&>(inStream);
    CPersistTraits<T> traits;
    long count;
    ReadCount(stream, &count);
    out.resize(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryIn(stream, out[i]);
}
template void __fastcall GFSerialiseVectorBinaryIn<NInventory::CItem>(CMemoryDataInputStream& stream, std::vector<NInventory::CItem>& out);
