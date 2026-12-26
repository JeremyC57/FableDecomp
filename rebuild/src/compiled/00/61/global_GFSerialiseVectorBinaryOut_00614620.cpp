// GFSerialiseVectorBinaryOut(CDataOutputStream& stream, const vector<CTCInventoryMap::CUIMiniMapMarker>& value) -- write the count, then each marker's region, name, position, graphic and angle
// Leaf: ??$GFSerialiseVectorBinaryOut@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614620, length 209 bytes (__fastcall stream, value).
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, WriteSLONG 0x00993EB0, WriteString 0x009959F0,
//   WriteFloat 0x00993EE0.
// Class (account C, 2026-12-26): on the shared headers (engine/CTCInventoryMap.h, CPersistTraits.h, CDataOutputStream.h), without a local writer; name as in FableWin.pdb.
// Shape: speed TU; the marker traits' TransferBinaryOut is inline: Region, the name length, the name, Position.X/Y, GraphicIndex, Angle.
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
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITESTRING
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCInventoryMap.h"

template <> inline void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryOut(CDataOutputStream& stream, const CTCInventoryMap::CUIMiniMapMarker& value)
{
    stream.WriteSLONG(value.Region);
    stream.WriteSLONG(value.DefNameLength);
    stream.WriteString(value.UIDefName);
    stream.WriteFloat(value.Position.X);
    stream.WriteFloat(value.Position.Y);
    stream.WriteSLONG(value.GraphicIndex);
    stream.WriteFloat(value.Angle);
}
template <class T>
void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count = value.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryOut(stream, value[i]);
}
template void __fastcall GFSerialiseVectorBinaryOut<CTCInventoryMap::CUIMiniMapMarker>(CDataOutputStream& stream, std::vector<CTCInventoryMap::CUIMiniMapMarker>& value);
