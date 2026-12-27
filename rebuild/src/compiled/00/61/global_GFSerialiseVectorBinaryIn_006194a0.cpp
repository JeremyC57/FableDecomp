// GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, vector<CTCInventoryMap::CUIMiniMapMarker>& out) -- read the count, resize the vector, then read every mini-map marker in place
// Leaf: ??$GFSerialiseVectorBinaryIn@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006194A0, length 184 bytes (__fastcall stream, out).
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, vector::resize 0x00619220, marker traits 0x00614AF0,
//   ReadWithSrcChunkOverflow 0x00993CA0.
// Class (account C, 2026-12-26): on the shared headers (engine/CTCInventoryMap.h, CPersistTraits.h, CMemoryDataInputStream.h), without a local reader; name as in FableWin.pdb.
//   The traits object is built first: its DefaultVal is the class's default marker. Speed-mode file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCInventoryMap.h"

template <> void std::vector<CTCInventoryMap::CUIMiniMapMarker, std::allocator<CTCInventoryMap::CUIMiniMapMarker> >::resize(unsigned int size);   // 0x00619220, out of line

template <class T>
void __fastcall GFSerialiseVectorBinaryIn(CMemoryDataInputStream& stream, std::vector<T>& out)
{
    CPersistTraits<T> traits;
    long count = stream.ReadSLONG();
    out.resize(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryIn(stream, out[i]);
}
template void __fastcall GFSerialiseVectorBinaryIn<CTCInventoryMap::CUIMiniMapMarker>(CMemoryDataInputStream& stream, std::vector<CTCInventoryMap::CUIMiniMapMarker>& out);
