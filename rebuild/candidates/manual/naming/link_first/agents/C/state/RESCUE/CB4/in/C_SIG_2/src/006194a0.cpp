// GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, vector<CTCInventoryMap::CUIMiniMapMarker>& out) -- read the count, resize the vector, then read every mini-map marker in place
// Leaf: ??$GFSerialiseVectorBinaryIn@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006194A0, length 184 bytes (__fastcall stream, out).
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, vector::resize 0x00619220, marker traits 0x00614AF0,
//   ReadWithSrcChunkOverflow 0x00993CA0.
// Model: engine/CMemoryDataInputStream.h + reader adapter; CUIMiniMapMarker {Region, UIDefName, Position, GraphicIndex, Angle}
//   is local (no engine header). Speed TU, no pragma: the traits' DefaultVal marker is built with `Region(0), UIDefName("", -1)`
//   and a body that zeroes the rest, which gives retail's `push -1 ; push offset ""` string construction.
#include "fable_compiler.h"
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
class CPersistContext;
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#include <new>
#include "engine/CTCInventoryMap.h"
template <class T> struct CPersistTraits {
    T DefaultVal;
    CPersistTraits() : DefaultVal() { }
    void TransferBinaryIn(CMemoryDataInputStream& stream, T& out);   // 0x00614AF0
};
FABLE_FORCEINLINE void ReadCount(CMemoryDataInputStreamReader& stream, long* out)
{
    long value;
    stream.Read(&value, sizeof(value));
    *out = value;
}
template <class T>
void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<T>& out)
{
    CPersistTraits<T> traits;
    long count;
    ReadCount((CMemoryDataInputStreamReader&)stream, &count);
    out.resize(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryIn(stream, out[i]);
}
template void __fastcall GFSerialiseVectorBinaryIn<CTCInventoryMap::CUIMiniMapMarker>(CMemoryDataInputStream& stream, std::vector<CTCInventoryMap::CUIMiniMapMarker>& out);