// Leaf: ?PKCTRList_IsLess_00c0fa80@@YGHPAUT@@0@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 1 of the libpk list tables 0x012B23F0 and 0x012B2518.
// Free __stdcall unsigned comparison of the member at +0x4: a < b.
#pragma pack(push,1)
struct T {
    char pad_0[0x4];
    unsigned int field;
};
#pragma pack(pop)
int __stdcall PKCTRList_IsLess_00c0fa80(T* a, T* b) { return a->field < b->field; }