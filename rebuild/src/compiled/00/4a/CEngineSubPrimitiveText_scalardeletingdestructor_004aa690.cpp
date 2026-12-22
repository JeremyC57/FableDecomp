// CEngineSubPrimitiveText::`scalar_deleting_destructor' @ 0x004AA690 (retail, 40 bytes) -- a scalar deleting destructor body (`??_G`, flags in the
// Leaf: ?ScalarDeletingDestructor_004aa690@@YIPAXPAXHI@Z
// Name: ScalarDeletingDestructor_004aa690 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
// stack slot, __thiscall shape modelled as __fastcall with a dead edx): destroys the members last-to-first,
// +0x4 CWideString (~ @ 0x0099B510), then +0x0 CWideString (~ @ 0x0099B510), and frees the block with operator delete
// (MSVCR71 thunk 0x00BFE9BC) when flags & 1. Each callee is declared under its own identity (vtable RTTI /
// retail labels); the class itself is not attributed, so it is named by address.
#pragma optimize("t", on)
class CWideString { public:                        // one word: CWideStringData*
    void* PStringData;
    ~CWideString();                         // 0x0099B510 (NoRefs at data+0xc, free(), instance count 0x013BCA20)
};
void __cdecl operator delete(void* block);  // MSVCR71 import thunk 0x00BFE9BC

#pragma pack(push, 1)
struct CObject_004aa690 {
    CWideString Member0;
    CWideString Member4;                        // +0x4
};
#pragma pack(pop)

void* __fastcall ScalarDeletingDestructor_004aa690(void* self, int, unsigned int flags)
{
    CObject_004aa690* object = static_cast<CObject_004aa690*>(self);
    object->Member4.~CWideString();
    object->Member0.~CWideString();
    if (flags & 1)
        operator delete(object);
    return self;
}
