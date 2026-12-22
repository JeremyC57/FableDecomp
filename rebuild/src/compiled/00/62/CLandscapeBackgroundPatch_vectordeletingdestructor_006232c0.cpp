// Byte-exact reconstruction of CLandscapeBackgroundPatch::`vector deleting destructor'
// Leaf: @ScalarDeletingDestructor_006232c0@12
// Name: ScalarDeletingDestructor_006232c0 is a generated link-only stand-in (owner 2026-12-21, EXTRA_RULES "generated link-only stand-in names"): there was
//   insufficient naming evidence for this address (no PDB name set, symbol map, RTTI, string or SDK name), so it takes
//   <stem>_<address>; the stem (ScalarDeletingDestructor) says what the body does. descriptive_names.tsv basis generated:link-only:dtor-shape; later evidence replaces it.
//   Weak hint (unproven, not a witness; owner 2026-12-21 "Yes to both": it no longer blocks a created name): PDB object order: egor:pos:?_Rrotate@?$_Tree@V?$_Tmap_traits@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharSt.
//   Deleting destructor; no reference found by gtable.py; class not determinable.
// retail 0x0047b300, __fastcall(self, uint flags) -> void*
//
// Pattern:
//   push esi; mov esi,ecx
//   lea ecx,[esi+4]; call innerDtor   ; scalar dtor of member/base at +4
//   test byte[esp+8],1; je S
//   push esi; call operator delete; add esp,4
// S: mov eax,esi; pop esi; ret 4

struct Sub;                 // subobject at offset +4
class CLandscapeBackgroundPatch { public:
    int   m_vtbl;           // +0  (vtable / first dword)
    Sub*  dummy;            // placeholder so member sits at +4
};

// scalar destructor operating on the subobject located at self+4.
// __fastcall => arg1 in ecx. Single pointer param = ecx.
class CWideString { public:
    ~CWideString();   // 0x0099B510 (Ego_r.pdb ??1CWideString@@QAE@XZ)
};

// operator delete (cdecl)

// __fastcall: this in ecx, flags on the stack. Model via __fastcall with an
// unused edx dummy so the real `flags` param lands on the stack (=> ret 4).
extern "C" void* __fastcall ScalarDeletingDestructor_006232c0(CLandscapeBackgroundPatch* self, int edxDummy, unsigned int flags)
{
    (void)edxDummy;
    // scalar dtor on the subobject at self+4
    ((CWideString*)((char*)self + 4))->~CWideString();
    if (flags & 1)
        operator delete(self);
    return self;
}