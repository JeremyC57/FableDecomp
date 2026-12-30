// Leaf: ?WriteToFile@C3DMeshFileBoneChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// C3DMeshFileBoneChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- four longs, the 3x4 matrix, the name, then the super-chunk base
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB9EA0, length 96 bytes.
// Callees: 0x00993EB0 WriteSLONG x4, 0x00994070 WriteMatrix3x4, 0x00995AE0 WriteNullTerminatedString, 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile
//
// ---- shared retail model for the C3DMeshFile*Chunk family (TLC Fable.exe) -----------------------
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// C3DMeshFileChunk base is 0x34 bytes; in retail TLC it is 0x2c (every derived member sits 8 bytes
// lower, and the vtable slots are the same).  The bytes decide, so this file models the retail layout
// with the PDB member names and says so here instead of including the disagreeing header.
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCOUNTEDPOINTER
class CMatrix3x4;
class CCharString;
class CDataOutputStream { public:                      // the shared header does not declare WriteMatrix3x4
    void WriteSLONG(long value);                        // 0x00993EB0
    void WriteMatrix3x4(const CMatrix3x4& matrix);      // 0x00994070
    void WriteNullTerminatedString(const CCharString& text); // 0x00995AE0
};
#include "engine/C3DMeshFileBoneChunk.h"

void C3DMeshFileBoneChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    out.WriteSLONG(BoneIndex);
    out.WriteSLONG(ParentIndex);
    out.WriteSLONG(FirstChildIndex);
    out.WriteSLONG(NextSiblingIndex);
    out.WriteMatrix3x4(LocalizationMatrix);
    out.WriteNullTerminatedString(Name);
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
