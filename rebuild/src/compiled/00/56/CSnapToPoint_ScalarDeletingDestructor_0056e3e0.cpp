// NCameraModes::CSnapToPoint::`scalar deleting destructor'(unsigned int) -- empty virtual destructor over NCameraModes::CCameraPointModeBase::~CCameraPointModeBase, this copy from one translation unit
// Leaf: ??_GCSnapToPoint@NCameraModes@@UAEPAXI@Z
// Naming (NF529, 2026-11-30; NF523 SELF_TARGET_VERDICTS row_self_wrong; ruling R524-3, NF522 0x00BDE860 form): RTTI (0x0124DE5C .?AVCSnapToPoint@NCameraModes@@, base
//   NCameraModes::CCameraPointModeBase@0, ghidra_out/rtti_bases.tsv) and the PDBs (Ego_d carved names ??_GCSnapToPoint@NCameraModes@@UAEPAXI@Z; FableWin.pdb ??_ECSnapToPoint@NCameraModes@@UAEPAXI@Z) put the class in namespace NCameraModes. No engine header models
//   NCameraModes::CSnapToPoint or its base NCameraModes::CCameraPointModeBase (engine/NCameraModes_CBase.h is CBase, two levels up), so the row-local models move: the
//   base stand-in CBase_0056e2d0 becomes NCameraModes::CCameraPointModeBase, and its `virtual void v00()` slot placeholder becomes the protected virtual destructor
//   0x0056E2D0 (FableWin.pdb ??1CCameraPointModeBase@NCameraModes@@MAE@XZ (0x021FEFC0; protected virtual), ??_E/??_G CCameraPointModeBase MAEPAXI in FableWin / Ego_d; RTTI slot 0 of the base vftable 0x0124DDDC is its deleting destructor). Same vfptr, same size and offsets (4 bytes, one
//   slot); slot 0 of the emitted ??_7CSnapToPoint@NCameraModes@@6B@ is now ??_ECSnapToPoint@NCameraModes@@UAEPAXI@Z. Was self ??_GCSnapToPoint@@UAEPAXI@Z, base dtor CBase_0056e2d0.
// Item 0 (NF534, 2026-11-30; RHP5-9 / RHP18-1): the `new` helper made this object emit the BASE vftable ??_7CCameraPointModeBase and a
//   30-byte pick-any ??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z, NEQ against retail's 49-byte body at 0x0056E2F0; the helper now
//   destroys instead of constructing, so only this class's vftable and deleting destructor are emitted (leaf unchanged).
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
namespace NCameraModes {
class CCameraPointModeBase {
protected:
    virtual ~CCameraPointModeBase();        // 0x0056E2D0
};

class CSnapToPoint : public CCameraPointModeBase {
public:
    virtual ~CSnapToPoint() { }
};
}

// VC7.1 emits a class's vtable (and the deleting destructor its slot 0 references) in every translation unit that
// runs the inline destructor; this helper is that destruction, nothing more. A qualified (non-virtual) call: the base
// class is never constructed here, so its vtable and its own deleting destructor (0x0056E2F0, 49 bytes in retail, the
// TU of 0x0056E2D0) are not emitted in this object (NF534 item 0; was `new NCameraModes::CSnapToPoint` in a MakeOne helper).
namespace {
void DestroyOne(NCameraModes::CSnapToPoint* p)
{
    p->NCameraModes::CSnapToPoint::~CSnapToPoint();
}
}
