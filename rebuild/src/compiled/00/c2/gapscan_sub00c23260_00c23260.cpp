// Leaf: ?PKCTRList_IsKeyLess_00c23260@@YGHPAUA@@PAUB@@@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 3 of the libpk list tables 0x012B38A8 and 0x012B3E38.
// Free __stdcall comparison: a->[0x0] < b->[0x10].
#pragma pack(push,1)
struct A {
    unsigned int field;
};
struct B {
    char pad_0[0x10];
    unsigned int field;
};
#pragma pack(pop)
int __stdcall PKCTRList_IsKeyLess_00c23260(A* a, B* b) { return a->field < b->field; }