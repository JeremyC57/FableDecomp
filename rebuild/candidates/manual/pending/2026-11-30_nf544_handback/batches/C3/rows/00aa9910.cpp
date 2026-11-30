// C3DMeshFileDummyObjectChunk::GetChunkInfo() const -- append six-decimal Direction XYZ to the inherited helper-point description
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail @ 0x00AA9910, 263 bytes. The later donor header puts chunk-derived fields +8; retail uses a 0x2c-byte C3DMeshFileChunk base, Position +0x2c, SubMeshIndex +0x38, BoneIndex +0x3c, Name +0x40 and Direction +0x44. FormatDouble is 0x009A08B0; inherited helper-point GetChunkInfo is 0x00AA96B0.
// Leaf: ?GetChunkInfo@C3DMeshFileDummyObjectChunk@@UBE?BVCCharString@@XZ
// Header port (NF544, 2026-11-30; PLAN2 P5a, NF524's port_onto_header recipe): the row-local model replaced by the shared header
//   engine/C3DMeshFileDummyObjectChunk.h (retail branch: the switches it names, as the landed 0x00AC62B0 / 0x00AB9C30 GetChunkInfo rows; the header asserts the
//   retail sizeof and C3DMeshFileChunk base 0x2c layout); defined on the real class in the Ego_r.pdb / FableWin.pdb spelling the header
//   declares (virtual, const CCharString by value: NF533-1). Was ?GetChunkInfo@C3DMeshFileDummyObjectChunk@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK
#define FABLE_RETAIL_C3DMESHFILEDUMMYOBJECTCHUNK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DMeshFileDummyObjectChunk.h"

CCharString FABLE_FASTCALL GFFloatToCharString(double n, long precision);   // 0x009A08B0 (Ego_r.pdb / FableWin.pdb)

const CCharString C3DMeshFileDummyObjectChunk::GetChunkInfo() const
{
    return C3DMeshFileHelperPointChunk::GetChunkInfo() + ", Direction: (" +
        GFFloatToCharString(Direction.X, 6) + ", " +
        GFFloatToCharString(Direction.Y, 6) + ", " +
        GFFloatToCharString(Direction.Z, 6);
}
