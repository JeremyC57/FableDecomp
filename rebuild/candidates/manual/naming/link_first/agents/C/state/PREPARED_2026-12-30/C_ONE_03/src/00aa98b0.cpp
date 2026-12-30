// Leaf: ?WriteToFile@C3DMeshFileHelperPointChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// C3DMeshFileHelperPointChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- position floats, two indices, name, then the super-chunk base
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA98B0, length 96 bytes.
// Callees: 0x00993EE0 WriteFloat x3, 0x00993EB0 WriteSLONG x2, 0x00995AE0 WriteNullTerminatedString, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// C3DMeshFileChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DMESHFILEHELPERPOINTCHUNK
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#include "engine/C3DMeshFileHelperPointChunk.h"

void C3DMeshFileHelperPointChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteFloat(Position.X);
    out.WriteFloat(Position.Y);
    out.WriteFloat(Position.Z);
    out.WriteSLONG(SubMeshIndex);
    out.WriteSLONG(BoneIndex);
    out.WriteNullTerminatedString(Name);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
