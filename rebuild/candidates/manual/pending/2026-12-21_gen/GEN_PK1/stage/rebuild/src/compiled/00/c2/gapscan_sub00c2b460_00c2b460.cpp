// Leaf: ?PKCTRList_IsEqual_00c2b460@@YG_NPAUT@@0@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 0 of the libpk list tables 0x012B42B0 and 0x012B43D0.
// Free __stdcall comparison of the member at +0x8 of two objects: a == b.
#pragma pack(push,1)
struct T {
    char pad_0[0x8];
    int field;
};
#pragma pack(pop)
bool __stdcall PKCTRList_IsEqual_00c2b460(T* a, T* b) { return a->field == b->field; }