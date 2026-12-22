// Leaf: ?PKCTRList_IsKeyLess_00c24b20@@YGHPAUT@@0@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 3 of the libpk list tables 0x012B3BA8 and 0x012B3DA8.
// Free __stdcall unsigned comparison of the member at +0x0: a < b.
#pragma pack(push,1)
struct T {
    unsigned int field;
};
#pragma pack(pop)
int __stdcall PKCTRList_IsKeyLess_00c24b20(T* a, T* b) { return a->field < b->field; }