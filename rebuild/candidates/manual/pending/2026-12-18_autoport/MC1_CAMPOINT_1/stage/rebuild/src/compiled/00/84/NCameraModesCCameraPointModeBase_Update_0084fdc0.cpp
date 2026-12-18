// NCameraModes::CCameraPointModeBase::Update() -- steer the camera to the point's desired position and look at the observed thing or along the point's direction
// Retail: Fable.exe (TLC, VC7.1) @ 0x0084FDC0, 221 bytes, plain `ret`.
// Leaf: ?Update@CCameraPointModeBase@NCameraModes@@UAEXXZ
// Identity: slot 1 of CCameraPointModeBase's vtable 0x0124DDDC (rebuild/manifest/rtti-vtables.tsv); Ego_r.pdb 0x00850390 + FableWin.pdb
//   0x029D6470 ?Update@CCameraPointModeBase@NCameraModes@@UAEXXZ.
// Callees: UpdateDesiredPos (slot 27, +0x6c); CBase::AddAttractorGoTo 0x0084E1A0 / AddIncidentalAttractorGoTo 0x0084E200 (weights 1 and 2);
//   IsTrackObservedThing (slot 28, +0x70); CBase::GetObservedThing 0x0084F1B0; CTCGraphicAppearance::GetCameraFocalPos 0x004C12D0 (inside
//   the inline GetStaticCameraFocalPos, argument 1.0f); GetLookDirection (slot 29, +0x74). Inline in retail: CBase::SetPosition (GoTo.Position
//   +0x54) and SetObservedPos (LookAt.Position +0x10), CThingGameObject::GetTCGraphicAppearance (+0x64), as the landed CRotateAround::Update
//   0x0087BD70.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingGameObject.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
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

void NCameraModes::CCameraPointModeBase::Update()
{
    C3DVector pos;
    UpdateDesiredPos(pos);
    if (!CutInto) {
        AddAttractorGoTo(pos, 1.0f);
        AddIncidentalAttractorGoTo(pos, 2.0f);
    } else {
        SetPosition(pos);
    }
    if (IsTrackObservedThing())
        SetObservedPos(GetObservedThing()->GetTCGraphicAppearance()->GetStaticCameraFocalPos());
    else
        SetObservedPos(pos + GetLookDirection());
}
