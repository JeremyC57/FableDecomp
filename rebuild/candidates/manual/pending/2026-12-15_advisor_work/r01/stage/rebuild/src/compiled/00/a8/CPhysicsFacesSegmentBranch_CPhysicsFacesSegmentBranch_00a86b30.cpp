// CPhysicsFacesSegmentBranch::CPhysicsFacesSegmentBranch(const CArray<C3DTriangle2>&, const CArray<C3DVector>&, const CPlane&, const CArray<unsigned short>&,
//   const CArray<unsigned short>&, long) -- stores the dividing plane, then builds each child: a further branch when the face set splits again, otherwise
//   a leaf holding the faces
// Leaf: ??0CPhysicsFacesSegmentBranch@@QAE@ABV?$CArray@VC3DTriangle2@@@@ABV?$CArray@VC3DVector@@@@ABVCPlane@@ABV?$CArray@G@@3J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A86B30, 409 bytes, `ret 18h`; Ego_r.pdb 0x00C09D20 (same name).
// TU: Option S thin row (pass 34 r01): the body is in the unit owner 0x00A85FF0 (one retail object 0x00A85F90..0x00A87140), included below with no code
//   of its own. Re-authored there on the shared headers (was a row-local CArray model whose declared-only copy bound ??0?$CArray@G@@QAE@ABV0@@Z to
//   0x00A87090; retail calls the vector<unsigned short> copy 0x00A87090 directly, the CArray copy being the 19-byte 0x00A870F0).
#include "../src/compiled/00/a8/CPhysicsFacesSegmentBranch_CPhysicsFacesSegmentBranch_00a85ff0.cpp"
