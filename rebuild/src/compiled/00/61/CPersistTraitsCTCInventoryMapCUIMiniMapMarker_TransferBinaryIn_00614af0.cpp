// CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryIn(CMemoryDataInputStream& stream, CUIMiniMapMarker& value) -- binary read of one minimap marker: reset it to a default marker, then Region, DefNameLength, the UIDefName string of that length, Position, GraphicIndex and Angle
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXAAVCMemoryDataInputStream@@AAVCUIMiniMapMarker@CTCInventoryMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614AF0, 688 bytes, `ret 8` (traits `this` unused).
// Ego_r.pdb: ?TransferBinaryIn@?$CPersistTraits@VCUIMiniMapMarker@CTCInventoryMap@@@@QAEXAAVCMemoryDataInputStream@@
//   AAVCUIMiniMapMarker@CTCInventoryMap@@@Z and the default constructor ??0CUIMiniMapMarker@CTCInventoryMap@@QAE@XZ;
//   CUIMiniMapMarker (0x1C bytes) = { long Region +0, CCharString UIDefName +4, C2DVector Position +8,
//   long DefNameLength +0x10, long GraphicIndex +0x14, float Angle +0x18 }.
// Callees: CCharString(const char*, long) @ 0x0099EBF0 ("" 0x0122D70E), CCharString::operator=(const CCharString&)
//   @ 0x0099EFB0, ~CCharString @ 0x0099EAE0, CDataInputStream::ReadWithSrcChunkOverflow @ 0x00993CA0,
//   CDataInputStream::ReadString(unsigned long) @ 0x00996BE0 (by-value CCharString through a hidden pointer).
// Shape: `value = CUIMiniMapMarker()` (the default temporary in the frame, its zero stores sunk past the operator=
//   argument push, the members copied one by one, the temporary's string destroyed), then CMemoryDataInputStream::Read
//   inlined six times (speed TU, `position += size`) through inline CPersistTraits<T>::TransferBinaryIn, each local in
//   the dead value-argument slot (`value` lives in edi); the name length read is forwarded in eax into
//   ReadString, whose result temporary also takes the value slot. No frame pointer.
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
#define FABLE_RETAIL_CDATAINPUTSTREAM_READSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCInventoryMap.h"

template <> void CPersistTraits<CTCInventoryMap::CUIMiniMapMarker>::TransferBinaryIn(CMemoryDataInputStream& stream, CTCInventoryMap::CUIMiniMapMarker& value)
{
    value = CTCInventoryMap::CUIMiniMapMarker();
    value.Region = stream.ReadSLONG();
    value.DefNameLength = stream.ReadSLONG();
    value.UIDefName = stream.ReadString(value.DefNameLength);
    value.Position.X = stream.ReadFloat();
    value.Position.Y = stream.ReadFloat();
    value.GraphicIndex = stream.ReadSLONG();
    value.Angle = stream.ReadFloat();
}
