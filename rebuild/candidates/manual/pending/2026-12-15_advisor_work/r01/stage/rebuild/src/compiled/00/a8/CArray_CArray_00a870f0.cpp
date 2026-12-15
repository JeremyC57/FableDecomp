// CArray<unsigned short>::CArray(const CArray<unsigned short>& other) -- Lionhead's user-written copy constructor: forwards to the STLport vector copy
// Leaf: ??0?$CArray@G@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A870F0, 19 bytes, thiscall, `ret 4` (`push other ; call 0x00A87090`); no caller in the exe.
// Identity: CArray<T>'s copy constructor is user-written in both PDBs' type records (engine/CArray.h, FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22);
//   the instance follows the vector<unsigned short> copy 0x00A87090 inside the physics-face-segment object. The table bound this spelling to 0x00A87090
//   from a row-local declaration (pass 34 r01 retargets it here).
// TU: Option S thin row (pass 34 r01): the pick-any copy the unit of owner 0x00A85FF0 emits (the Leaf ctor's member copy); included below with no code of its own.
#include "../src/compiled/00/a8/CPhysicsFacesSegmentBranch_CPhysicsFacesSegmentBranch_00a85ff0.cpp"
