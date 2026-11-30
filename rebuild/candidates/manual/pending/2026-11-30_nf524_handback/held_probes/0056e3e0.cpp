// CSnapToPoint::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over CBase_0056e2d0::~CBase_0056e2d0, this copy from one translation unit
// Leaf: ??_GCSnapToPoint@NCameraModes@@UAEPAXI@Z
// Naming (NF524, 2026-11-30; NF523 SELF_TARGET_VERDICTS row_self_wrong, R523-3): RTTI and the PDBs (Ego_d ??_G (egod_carved_names.tsv); FableWin.pdb ??_E) put the class in
//   namespace NCameraModes; no engine header models NCameraModes::CSnapToPoint, so the row-local class moves into the namespace (a local-model respell, DEBT;
//   the base stays the row-local CBase_0056e2d0 stand-in, its v00 slot placeholder unchanged). Self ??_GCSnapToPoint@@UAEPAXI@Z -> ??_GCSnapToPoint@NCameraModes@@UAEPAXI@Z; the
//   vftable the row emits becomes ??_7CSnapToPoint@NCameraModes@@6B@.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056E3E0, oracle length 36 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov dword ptr [esi],offset CSnapToPoint::`vftable' ; call CBase_0056e2d0::~CBase_0056e2d0 ; test byte ptr [esp+8],1 ; je K ; push esi ; call operator delete ; add esp,4 ; K: mov eax,esi ; pop esi ; ret 4
// Compiler-generated deleting destructor for an empty inline `virtual ~CSnapToPoint() {}`: installs this
// class's vtable (0x0124DE5C, rtti-vtables.tsv), runs the base destructor @ 0x0056E2D0 (its
// manifest label is kept only when unique) and frees the object when bit 0 of the flag is set
// (operator delete @ 0x00BFE9BC, landed-trusted). Re-emitted per translation unit; this file is the
// copy at this address. One of 12 bodies of this shape.
struct CBase_0056e2d0 {
    virtual void v00();
    ~CBase_0056e2d0();                          // 0x0056E2D0
};

namespace NCameraModes {
struct CSnapToPoint : CBase_0056e2d0 {
    virtual ~CSnapToPoint() { }
};
}

// VC7.1 emits a class's vtable (and the deleting destructor it references) in every translation
// unit that constructs the object; this helper is that construction, nothing more.
void* MakeOne()
{
    return new NCameraModes::CSnapToPoint;
}