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
class CGameCameraManager;
class CCameraModeDef;
#include "engine/C3DVector.h"
#include <new>                                         // placement new (the scaffolding use below)
template <class T> class CDefPointer;
namespace NCameraModes {
class CBase { public:
    virtual void v00();
    unsigned char _body[0xa0];                     // +0x04..+0xa3 (retail)
    CBase(CGameCameraManager* manager, const CDefPointer<const CCameraModeDef>& def);   // 0x0084E420
};
struct CSimplePointBase : CBase {                  // vtable 0x01277644
    C3DVector StartPos;                            // +0xa4
    C3DVector Position;                            // +0xb0
    C3DVector LookAtPos;                           // +0xbc
    bool      AllowLookAround;                     // +0xc8
    virtual void v00();
    CSimplePointBase(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def,
                     const C3DVector& position, const C3DVector& lookAt, bool allowLookAround);
};

inline CSimplePointBase::CSimplePointBase(CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def,
                                   const C3DVector& position, const C3DVector& lookAt, bool allowLookAround)
    : CBase(&manager, def), Position(position), LookAtPos(lookAt), AllowLookAround(allowLookAround)
{
}
}
namespace {
// Fidelity: scaffolding, not retail (NF542; the NF535-1 / NF537-3 / NF540 W3 form, as 0x00550A70): this internal, never-called use makes
//   VC7.1 emit the constructor as a pick-any COMDAT, so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
#pragma inline_depth(0)
void EmitCSimplePointBaseConstructor(void* where, CGameCameraManager& manager, const CDefPointer<const CCameraModeDef>& def,
                     const C3DVector& position, const C3DVector& lookAt, bool allowLookAround)
{
    new (where) NCameraModes::CSimplePointBase(manager, def, position, lookAt, allowLookAround);
}
#pragma inline_depth()
}
