// Leaf: ?PKCTRList_IsEqual_00c0fc90@@YG_NPAUT@@0@Z
// Name: generated link-only stand-in (libpk has no PDB or RTTI; no name evidence). Virtual list comparator: slot 0 of the libpk list tables 0x012B2440 and 0x012B2560.
// Free __stdcall comparison of the member at +0x28 of two objects: a == b.
#pragma pack(push,1)
struct T {
    char pad_0[0x28];
    int field;
};
#pragma pack(pop)
bool __stdcall PKCTRList_IsEqual_00c0fc90(T* a, T* b) { return a->field == b->field; }