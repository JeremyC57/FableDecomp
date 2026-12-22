#pragma optimize("t", on)
// Leaf: ?ScalarDeletingDestructor_00a37850@@YIPAXPAXHI@Z
// Name: ScalarDeletingDestructor_00a37850 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
class CCharString { public:
    ~CCharString();   // 0x0099EAE0 (Ego_r.pdb ??1CCharString@@QAE@XZ)
};
extern void __fastcall AutoTinyCompositeDestructor_00a376a0(void* self);
void* __fastcall ScalarDeletingDestructor_00a37850(void* self, int, unsigned int flags)
{
    ((CCharString*)(static_cast<unsigned char*>(self) + 16))->~CCharString();
    AutoTinyCompositeDestructor_00a376a0(self);
    if (flags & 1)
        operator delete(self);
    return self;
}