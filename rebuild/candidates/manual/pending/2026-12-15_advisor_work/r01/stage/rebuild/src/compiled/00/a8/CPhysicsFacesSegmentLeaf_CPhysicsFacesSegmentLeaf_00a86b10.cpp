// CPhysicsFacesSegmentLeaf::CPhysicsFacesSegmentLeaf(const CArray<unsigned short>& triangle_indices) -- stores the leaf vftable and copies the face indices
// Leaf: ??0CPhysicsFacesSegmentLeaf@@QAE@ABV?$CArray@G@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A86B10, 28 bytes, thiscall, `ret 4`; no caller in the exe (both uses in 0x00A86B30 expand it).
// Identity: Ego_r.pdb 0x00C09D00 ??0CPhysicsFacesSegmentLeaf@@QAE@ABV?$CArray@G@@@Z, between GetCollidedWithTriangles and the Branch ctor as in retail.
// Callees: the vector<unsigned short> copy 0x00A87090 (the inline CArray copy forwards to it, ecx = this+4).
// TU: Option S thin row (pass 34 r01): VC7.1 emits the header's inline ctor (engine/CPhysicsFacesSegmentLeaf.h, PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32)
//   as a pick-any COMDAT in the unit of owner 0x00A85FF0, which constructs leaves; included below with no code of its own.
#include "../src/compiled/00/a8/CPhysicsFacesSegmentBranch_CPhysicsFacesSegmentBranch_00a85ff0.cpp"
