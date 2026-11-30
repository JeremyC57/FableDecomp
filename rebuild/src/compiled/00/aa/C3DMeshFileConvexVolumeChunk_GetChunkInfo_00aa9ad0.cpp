// C3DMeshFileConvexVolumeChunk::GetChunkInfo() const -- "Name: " + Name, built straight into the hidden return slot
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AA9AD0, length 51 bytes.
// Callees: 0x0099EBF0 CCharString(const char*, long), 0x0099F570 __fastcall operator+(const CCharString&, const CCharString&), 0x0099EAE0 ~CCharString
// Leaf: ?GetChunkInfo@C3DMeshFileConvexVolumeChunk@@UBE?BVCCharString@@XZ
// Header port (NF548, 2026-11-30; F544-13, PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/C3DMeshFileConvexVolumeChunk.h (retail branch: the switches it names, as the landed C3 rows 0x00AA96B0 / 0x00AAACD0; the header asserts
//   the retail sizeof and the C3DMeshFileChunk base 0x2c layout); defined on the real class in the Ego_r.pdb / FableWin.pdb
//   spelling the header declares (virtual, const CCharString by value: NF533-1). Was ?GetChunkInfo@C3DMeshFileConvexVolumeChunk@@UBE?AVCCharString@@XZ.
//   One unit with the class's vftable emitters (the ctor and CreateNewInstance rows: their row-local slot 2 now names this spelling).
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/C3DMeshFileConvexVolumeChunk.h"

const CCharString C3DMeshFileConvexVolumeChunk::GetChunkInfo() const
{
    return CCharString("Name: ", -1) + Name;
}
