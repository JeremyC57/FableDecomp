// GFSerialiseVectorBinaryOut(CDataOutputStream& stream, const vector<CTCInventoryMap::CUIMiniMapMarker>& value) -- write the count, then each marker's region, name, position, graphic and angle
// Leaf: ??$GFSerialiseVectorBinaryOut@VCUIMiniMapMarker@CTCInventoryMap@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614620, length 209 bytes (__fastcall stream, value).
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, WriteSLONG 0x00993EB0 (NF197: respelled from the
//   stand-in CDataOutputStreamWriter::WriteLong onto the row's CDataOutputStream class, Ego_r.pdb ?WriteSLONG@CDataOutputStream@@QAEXJ@Z), WriteString 0x009959F0,
//   WriteFloat 0x00993EE0.
// Model: engine/CDataOutputStream.h, engine/CTCInventoryMap.h.
// Shape: speed TU; the marker traits' TransferBinaryOut is inline: Region, the name length, the name, Position.X/Y, GraphicIndex, Angle.
#include "fable_compiler.h"
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITESTRING
#include "engine/CDataOutputStream.h"
class CPersistContext;
#include "engine/CTCInventoryMap.h"

template <class T> struct CPersistTraits {
    T DefaultVal;
    CPersistTraits() : DefaultVal() { }
    void TransferBinaryOut(CDataOutputStream& stream, const T* value) const;
};
template <> FABLE_FORCEINLINE void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryOut(CDataOutputStream& stream, const CTCInventoryMap::CUIMiniMapMarker* value) const
{
    stream.WriteSLONG(value->Region);
    stream.WriteSLONG(value->DefNameLength);
    stream.WriteString(value->UIDefName);
    stream.WriteFloat(value->Position.X);
    stream.WriteFloat(value->Position.Y);
    stream.WriteSLONG(value->GraphicIndex);
    stream.WriteFloat(value->Angle);
}
template <class T>
void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count = value.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryOut(stream, &value[i]);
}
template void __fastcall GFSerialiseVectorBinaryOut<CTCInventoryMap::CUIMiniMapMarker>(CDataOutputStream& stream, std::vector<CTCInventoryMap::CUIMiniMapMarker>& value);