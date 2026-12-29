// CContainmentVolume::SaveBinary(CDataOutputStream& stream) -- writes the plane count, then the plane array as one compressed block
// Leaf: ?SaveBinary@CContainmentVolume@@QAEXAAVCDataOutputStream@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75400, 42 bytes (+ int3 padding), `ret 4`.
// Callees: CDataOutputStream::WriteULONG @ 0x00993EA0, CDataOutputStream::WriteCompressed @ 0x00996610.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM_WRITECOMPRESSED
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CCONTAINMENTVOLUME_SAVEBINARY_DECL
#include "fable_string.h"
#include "engine/CContainmentVolume.h"
#include "engine/CPlane.h"
#include "engine/CDataOutputStream.h"

void CContainmentVolume::SaveBinary(CDataOutputStream& stream)
{
    stream.WriteULONG(Size);
    stream.WriteCompressed(ContainmentPlanes, Size * sizeof(CPlane));
}
