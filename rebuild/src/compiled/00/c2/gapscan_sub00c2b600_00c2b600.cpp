// Leaf: ?PKCTRList_IsKeyEqual_00c2b600@@YG_NPAUA@@PAUB@@@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 2 of the libpk list tables 0x012B42F8 and 0x012B4418.
// Free __stdcall comparison: a->[0x0] == b->[0x4].
#pragma pack(push,1)
struct A {
    int field;
};
struct B {
    char pad_0[0x4];
    int field;
};
#pragma pack(pop)
bool __stdcall PKCTRList_IsKeyEqual_00c2b600(A* a, B* b) { return a->field == b->field; }