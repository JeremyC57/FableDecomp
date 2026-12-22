// Leaf: ?PKCTRList_IsKeyEqual_00c25010@@YG_NPAUA@@PAUB@@@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 2 of the libpk list tables 0x012B3C88 and 0x012B3F58.
// Free __stdcall comparison: a->[0x0] == b->[0x18].
#pragma pack(push,1)
struct A {
    int field;
};
struct B {
    char pad_0[0x18];
    int field;
};
#pragma pack(pop)
bool __stdcall PKCTRList_IsKeyEqual_00c25010(A* a, B* b) { return a->field == b->field; }