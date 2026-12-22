// CEngineSubPrimitiveText::`scalar_deleting_destructor' @ 0x00A3F700 (retail, 40 bytes) -- a scalar deleting destructor body (`??_G`, flags in the
// Leaf: ?ScalarDeletingDestructor_00a3f700@@YIPAXPAXHI@Z
// Name: ScalarDeletingDestructor_00a3f700 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
// stack slot, __thiscall shape modelled as __fastcall with a dead edx): destroys the members last-to-first,
// +0x4 CCharString (~ @ 0x0099EAE0), then +0x0 CCharString (~ @ 0x0099EAE0), and frees the block with operator delete
// (MSVCR71 thunk 0x00BFE9BC) when flags & 1. Each callee is declared under its own identity (vtable RTTI /
// retail labels); the class itself is not attributed, so it is named by address.
#pragma optimize("t", on)
class CCharString { public:                        // one word: CCharStringData*
    void* PStringData;
    ~CCharString();                         // 0x0099EAE0 (release @ 0x0099E9B0, instance count 0x013BD800)
};
void __cdecl operator delete(void* block);  // MSVCR71 import thunk 0x00BFE9BC

#pragma pack(push, 1)
struct CObject_00a3f700 {
    CCharString Member0;
    CCharString Member4;                        // +0x4
};
#pragma pack(pop)

void* __fastcall ScalarDeletingDestructor_00a3f700(void* self, int, unsigned int flags)
{
    CObject_00a3f700* object = static_cast<CObject_00a3f700*>(self);
    object->Member4.~CCharString();
    object->Member0.~CCharString();
    if (flags & 1)
        operator delete(object);
    return self;
}
