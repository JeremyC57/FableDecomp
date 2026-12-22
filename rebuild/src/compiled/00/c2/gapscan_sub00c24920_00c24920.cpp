// Leaf: ?PKCTRList_IsKeyLess_00c24920@@YGHPAUA@@PAUB@@@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 3 of the libpk list tables 0x012B3B58 and 0x012B3D60.
// Free __stdcall comparison: a->[0x0] < b->[0x1c].
#pragma pack(push,1)
struct A {
    unsigned int field;
};
struct B {
    char pad_0[0x1c];
    unsigned int field;
};
#pragma pack(pop)
int __stdcall PKCTRList_IsKeyLess_00c24920(A* a, B* b) { return a->field < b->field; }