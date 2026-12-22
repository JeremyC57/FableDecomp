// Leaf: ?PKCTRList_IsKeyLess_00c25030@@YGHPAUA@@PAUB@@@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 3 of the libpk list tables 0x012B3C88 and 0x012B3F58.
// Free __stdcall comparison: a->[0x0] < b->[0x18].
#pragma pack(push,1)
struct A {
    unsigned int field;
};
struct B {
    char pad_0[0x18];
    unsigned int field;
};
#pragma pack(pop)
int __stdcall PKCTRList_IsKeyLess_00c25030(A* a, B* b) { return a->field < b->field; }