// C3DMeshFileTrianglesChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- the triangle count, the three 16-bit indices of every triangle, then the super-chunk's children
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABBF30, length 131 bytes.
// Leaf: ?WriteToFile@C3DMeshFileTrianglesChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: 0x00993EA0 CDataOutputStream::WriteULONG, 0x00993E80 CDataOutputStream::WriteUShort (writes 2 bytes
// through slot 4), 0x00AA78C0 CChunkedFileSuperChunk::WriteToFile.
// Shape: Triangles is a retail CArray (three pointers) of 6-byte index triples at +0x2c, so the count is the
// byte span divided by 6 (`imul 0x2AAAAAAB`, no shift). VC strength-reduces the indexed loop into a byte
// offset in ebp and a down-counter parked in the dead `out` argument slot (`out` lives in edi).
//
// The PDB header rebuild/include/engine/<Class>.h comes from Ego_r.pdb, a later build in which the
// C3DMeshFileChunk base is 0x34 bytes and CArray<T> is 0x10 bytes; in retail TLC the base is 0x2c
// (every derived member sits 8 bytes lower, the vtable slots are the same) and CArray<T> is three
// pointers (0x0c: the XUVTangent factory allocates 0x28 bytes for two CArrays behind a 0x10 base).
// The bytes decide, so this file models the retail layout with the PDB member names and says so here
// instead of including the disagreeing header.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/C3DMeshFileTrianglesChunk.h"

void C3DMeshFileTrianglesChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver& saver) const
{
    unsigned long count = TriangleList.size();
    out.WriteULONG(count);
    for (unsigned long i = 0; i < count; ++i) {
        const C3DTriangle2& triangle = TriangleList[i];
        out.WriteUWORD(triangle.GetVertexIndex(0));
        out.WriteUWORD(triangle.GetVertexIndex(1));
        out.WriteUWORD(triangle.GetVertexIndex(2));
    }
    CChunkedFileSuperChunk::WriteToFile(out, saver);
}
