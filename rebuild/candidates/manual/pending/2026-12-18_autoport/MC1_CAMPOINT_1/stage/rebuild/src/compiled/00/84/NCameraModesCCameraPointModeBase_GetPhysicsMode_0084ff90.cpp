// NCameraModes::CCameraPointModeBase::GetPhysicsMode() -- the camera-point modes' physics: a go-to / outside-simple / cartesian physics leaf owned through a new counted pointer
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084FF90, 108 bytes, `ret 4` (CCountedPointer returned through the hidden pointer).
// Leaf: ?GetPhysicsMode@CCameraPointModeBase@NCameraModes@@UAE?AV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@XZ
// Identity: slot 26 of CCameraPointModeBase's vtable 0x0124DDDC (rebuild/manifest/rtti-vtables.tsv; the only reference); Ego_r.pdb +
//   FableWin.pdb ?GetPhysicsMode@CCameraPointModeBase@NCameraModes@@UAE?AV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@XZ.
// Callees: operator new 0x00BFEA1A (0x14-byte leaf, 0xc-byte pointer info), CPhysicsLeaf<CPhysicsTargetModelGoTo,
//   CPhysicsForceModelGotoOutsideSimple, CPhysicsCoordCartesian>::CPhysicsLeaf(CBase&, const CGameCameraManager&) 0x00850580 (landed); the
//   info block's delete function CCountedPointer<CSubComponentBase>::DeleteData 0x00850000.
// Model / shape: the landed twin NCameraModes::CFixedDolly::GetPhysicsMode 0x0087B770 (same slot, rigid leaf), with this class's leaf, on the
//   shared CBase / CPhysicsLeaf headers (as the landed CMoveOnCylinder::OnInit 0x0085C7D0).
#define FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CYLINDER
#include "engine/NCameraModes_CPhysicsLeaf.h"
namespace NCameraModes { class CPhysicsForceModelGotoOutsideSimple; class CPhysicsCoordCartesian; }
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#include "engine/NCameraModes_CBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NCameraModes {
// No shared header for NCameraModes::CCameraPointModeBase (RTTI : CBase): the real class, Ego_r.pdb members 0x24 lower in retail
// (CBase is 0xa4 there, 0xc8 in Ego_r), as the landed GetDefaultFOV 0x0056E270; its own virtuals in retail slot order (vtable 0x0124DDDC).
class CCameraPointModeBase : public CBase {
public:
    virtual void Update();                                              //  1 0x0084FDC0
    virtual float GetDefaultFOV() const;                                // 18 0x0056E270
    virtual void OnInit();                                              // 21 0x0084FEA0
    virtual void OnDie();                                               // 22 0x0084FDB0
    virtual void OnInitLeaf();                                          // 24 0x0056E280
    virtual void OnDieLeaf();                                           // 25 0x0056E290
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode();        // 26 0x0084FF90
    virtual void UpdateDesiredPos(C3DVector& pos) = 0;                  // 27
    virtual bool IsTrackObservedThing() const;                          // 28 0x0056E2A0
    virtual C3DVector GetLookDirection() const;                         // 29 0x0056E2B0
    CIntelligentPointer<const CThing> PCameraPoint;                     // +0xa4
    C3DVector Pos;                                                      // +0xac
    float FOV;                                                          // +0xb8
    bool CutInto;                                                       // +0xbc
    bool CutOutOf;                                                      // +0xbd
};
}

CCountedPointer<NCameraModes::CSubComponentBase> NCameraModes::CCameraPointModeBase::GetPhysicsMode()
{
    return CCountedPointer<CSubComponentBase>(new CPhysicsLeaf<CPhysicsTargetModelGoTo, CPhysicsForceModelGotoOutsideSimple, CPhysicsCoordCartesian>(*this, GetCameraManager()));
}
