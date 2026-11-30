// C3DMeshFileHelperPointChunk::GetChunkInfo() const -- "Name: <n>, Position: (x, y, z), Sub-mesh: <s>, Bone: <b>"
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail @ 0x00AA96B0, 425 bytes (ret 4: hidden CCharString result).
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0,
//   operator+(const CCharString&, const CCharString&) 0x0099F570, operator+(const CCharString&, const char*) 0x0099F600,
//   GFIntToCharString(long) 0x0099F830 (__fastcall, hidden result in ecx), CCharString::FormatDouble(long, double) 0x009A08B0.
// Shape: one right-to-left evaluated concatenation chain. VC7.1 builds every leaf operand first (Bone, Sub-mesh,
// Z, Y, X, then the explicit "Name: " string), then folds the eleven operator+ calls left to right; the last
// result is built straight into the caller's hidden result slot and the 16 temporaries die in reverse order.
// Layout: retail C3DMeshFileChunk base is 0x2c bytes (the Ego_r.pdb header puts it at 0x34, every member 8 higher);
// Position +0x2c, SubMeshIndex +0x38, BoneIndex +0x3c, Name +0x40 -- the same retail model as the landed
// C3DMeshFileHelperPointChunk ctor (0x00AA9B20) and C3DMeshFileDummyObjectChunk::GetChunkInfo (0x00AA9910).
// Leaf: ?GetChunkInfo@C3DMeshFileHelperPointChunk@@UBE?BVCCharString@@XZ
// Header port (NF544, 2026-11-30; PLAN2 P5a, NF524's port_onto_header recipe): the row-local model replaced by the shared header
//   engine/C3DMeshFileHelperPointChunk.h (retail branch: the switches it names, as the landed 0x00AC62B0 / 0x00AB9C30 GetChunkInfo rows; the header asserts the
//   retail sizeof and C3DMeshFileChunk base 0x2c layout); defined on the real class in the Ego_r.pdb / FableWin.pdb spelling the header
//   declares (virtual, const CCharString by value: NF533-1). Was ?GetChunkInfo@C3DMeshFileHelperPointChunk@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DMeshFileHelperPointChunk.h"

CCharString FABLE_FASTCALL GFFloatToCharString(double n, long precision);   // 0x009A08B0 (Ego_r.pdb / FableWin.pdb)
CCharString FABLE_FASTCALL GFIntToCharString(long value);                     // 0x0099F830 (Ego_r.pdb / FableWin.pdb)

const CCharString C3DMeshFileHelperPointChunk::GetChunkInfo() const
{
    return CCharString("Name: ") + Name + ", Position: (" +
        GFFloatToCharString(Position.X, 6) + ", " +
        GFFloatToCharString(Position.Y, 6) + ", " +
        GFFloatToCharString(Position.Z, 6) + "), Sub-mesh: " +
        GFIntToCharString(SubMeshIndex) + ", Bone: " +
        GFIntToCharString(BoneIndex);
}
