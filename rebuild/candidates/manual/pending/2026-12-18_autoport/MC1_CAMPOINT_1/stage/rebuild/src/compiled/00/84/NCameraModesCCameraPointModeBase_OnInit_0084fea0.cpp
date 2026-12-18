// NCameraModes::CCameraPointModeBase::OnInit() -- read the camera point's cut flags, position and FOV, then either add the point physics or cut straight to it
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084FEA0, 236 bytes, plain `ret`.
// Leaf: ?OnInit@CCameraPointModeBase@NCameraModes@@UAEXXZ
// Identity: slot 21 of CCameraPointModeBase's vtable 0x0124DDDC (rebuild/manifest/rtti-vtables.tsv); Ego_r.pdb 0x00850480 + FableWin.pdb
//   0x029D6040 ?OnInit@CCameraPointModeBase@NCameraModes@@UAEXXZ.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (operator-> on PCameraPoint, twice); CVectorMap::LowerBound 0x004365B0 inside the
//   inline CThing::PeekTC<const CTCCameraPointDefinitionBase> (type 63); CThing::GetPos 0x004C73D0; GetPhysicsMode (slot 26, +0x68);
//   CBase::AddSubComponent 0x0084E810; OnInitLeaf (slot 24, +0x60). Inline in retail: CTCCameraPointDefinitionBase::IsCutInto / IsCutOutOf /
//   GetFOV, CBase::SetFOV, CGameCameraManager::SetSingleCut (FableWin debug order: flag, then the camera copy) / SetCameraAngleChange.
// Shape: the component is used unchecked (an absent component reads the out slot, as retail; the landed CTrack::OnInitLeaf 0x0087B840);
//   FOV stored as degrees * 1/360 (0x01238E00, as CBase::GetDefaultFOV 0x0084D790).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#define FABLE_RETAIL_CGAMECAMERAMANAGER
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SINGLECUT
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SINGLECUT_FLAG_FIRST
#define FABLE_RETAIL_CGAMECAMERAMANAGER_SETCAMERAANGLECHANGE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_CUT_ACCESSORS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCCameraPointGeneralCase.h"
#include "engine/CGameCameraManager.h"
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

void NCameraModes::CCameraPointModeBase::OnInit()
{
    const CTCCameraPointDefinitionBase* camera_point;
    PCameraPoint->PeekTC(&camera_point);
    CutInto = camera_point->IsCutInto();
    CutOutOf = camera_point->IsCutOutOf();
    Pos = PCameraPoint->GetPos();
    FOV = camera_point->GetFOV() / 360.0f;
    if (!CutInto) {
        AddSubComponent(GetPhysicsMode(), false);
    } else {
        SetFOV(FOV);
        GetCameraManager().SetSingleCut();
        GetCameraManager().SetCameraAngleChange(true);
    }
    OnInitLeaf();
}
