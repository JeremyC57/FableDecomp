// C3DMeshFileXBoundingBoxChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const -- centre and diagonal, six floats; the saver is unused and there is no base call
// Leaf: ?WriteToFile@C3DMeshFileXBoundingBoxChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA4B90, length 79 bytes, `ret 8`.
// Callees: CDataOutputStream::WriteFloat 0x00993EE0 x6
// Identity (P4A_E3E): slot 8 of C3DMeshFileXBoundingBoxChunk's vftable 0x0129E2FC (rebuild/manifest/rtti-vtables-full.tsv); the Ego_r.pdb and FableWin.pdb name
//   sets. Was the made-up ?WriteToFile@C3DMeshFileXBoundingBoxChunk_Methods@@QBE... on a `_Methods` stand-in. Now on the shared headers engine/C3DMeshFileXBoundingBoxChunk.h
//   (FABLE_RETAIL_ branch: the polymorphic class behind the 0x10 CChunkedFileChunk base) and engine/CDataOutputStream.h, as the landed sibling
//   0x00AA4AF0 C3DMeshFileXTextureIndexChunk::WriteToFile.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_C3DMESHFILEXBOUNDINGBOXCHUNK
#include "engine/C3DMeshFileXBoundingBoxChunk.h"
#include "engine/CDataOutputStream.h"

void C3DMeshFileXBoundingBoxChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver&) const
{
    out.WriteFloat(Center.X);
    out.WriteFloat(Center.Y);
    out.WriteFloat(Center.Z);
    out.WriteFloat(Diagonal.X);
    out.WriteFloat(Diagonal.Y);
    out.WriteFloat(Diagonal.Z);
}
