// NCameraModes::CSimplePointBase::CSimplePointBase(CGameCameraManager*, const CDefPointer<CCameraModeDef>&, const C3DVector& position, const C3DVector& lookAt, bool allowLookAround) -- the camera-mode root, this class's vtable, the camera position and look-at point copied and the look-around flag stored
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00873A10, length 112 bytes.
// Leaf: ??0CSimplePointBase@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVC3DVector@@2_N@Z
// NF539 (2026-11-30; item 4, NF533-1 screen): the self ??0CSimplePointBase@NCameraModes@@QAE@PAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVC3DVector@@2_N@Z respelled to the PDB spelling ??0CSimplePointBase@NCameraModes@@QAE@AAVCGameCameraManager@@ABV?$CDefPointer@$$CBVCCameraModeDef@@@@ABVC3DVector@@2_N@Z (the one the
//   table binds here; engine/NCameraModes_CSimplePointBase.h declares it so). R489-3: the parameter is never null-tested, reassigned or indexed; the same pushed address.
// NF542 (2026-11-30; item 1, F539-7, unit 00873a10): the landed 0x00873930 (CLookAtFrontInit::Alloc) also defines this self (retail's own body, EQ) for its vtable; both
//   copies become pick-any (NF535-1 / NF537-3 form): the definition is row-carried `inline` with an anonymous-namespace inline_depth(0)
//   use below, so this object emits the self pick-any (leaf raw-equal) and the unit link removes HEAD's strong duplicate.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Callees: NCameraModes::CBase::CBase(CGameCameraManager*, ...) @ 0x0084E420 (two arguments; manifest
//          "CActionParam_Constructor" is garbage, see the landed CSnapToPoint 0x0056E330).
// Label: the catalog's "CLookAtFront::CLookAtFront" is propagated -- the only vtable stored, 0x01277644, is
// NCameraModes::CSimplePointBase (CLookAtFront's is 0x01277714). Ego_r.pdb CSimplePointBase: StartPos +0xc8,
// Position +0xd4, LookAtPos +0xe0, AllowLookAround +0xec; the retail root is 0x24 bytes narrower (+0xa4/+0xb0/
// +0xbc/+0xc8 here).
// Shape: C3DVector members copied word by word through an inline memberwise user copy constructor (the loads
// interleave with the stores); the flag byte last; `ret 14h`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_NCAMERAMODES_CSIMPLEPOINTBASE_CTOR_INLINE
#include "engine/NCameraModes_CSimplePointBase.h"

namespace {
struct __declspec(novtable) CSimplePoint : NCameraModes::CSimplePointBase {   // Fidelity: scaffolding, not retail; unused: no class of Fable.exe; the base is abstract; novtable: it writes no class table of its own
    CSimplePoint(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const C3DVector& p, const C3DVector& l, bool a)
        : CSimplePointBase(cam_man, cam_mode_def, p, l, a) {}
    virtual NCameraModes::EMode GetModeType() const;
};
#pragma inline_depth(0)
// Scaffolding, not retail: the class is abstract, so a derived class's constructor calls its constructor. Internal to this file; never called.
void* ReferenceConstructor(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const C3DVector& p, const C3DVector& l, bool a)   // Fidelity: scaffolding, not retail; unused: a call of the constructor, so that the compiler writes its copy
{
    return new CSimplePoint(cam_man, cam_mode_def, p, l, a);
}
#pragma inline_depth()
}
