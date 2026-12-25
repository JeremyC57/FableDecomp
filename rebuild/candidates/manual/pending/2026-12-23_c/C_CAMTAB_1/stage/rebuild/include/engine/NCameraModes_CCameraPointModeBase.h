#ifndef FABLE_ENGINE_NCAMERAMODES_CCAMERAPOINTMODEBASE_H
#define FABLE_ENGINE_NCAMERAMODES_CCAMERAPOINTMODEBASE_H
// Retail camera-mode class (kit C_CAMTAB_1, 2026-12-25): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NCameraModes {
class CCameraPointModeBase : public CBase {
public:
    CCameraPointModeBase(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& camera_point);
    virtual void OnInit();                                       // slot 21, 0x0084FEA0
    virtual void OnDie();                                        // slot 22, 0x0084FDB0
    virtual void Update();                                       // slot 1, 0x0084FDC0
    virtual bool IsUseRightStickLookAround() const;              // slot 4, 0x0056E260
    virtual float GetDefaultFOV() const;                         // slot 18, 0x0056E270
    virtual void OnInitLeaf();                                   // slot 24, 0x0056E280
    virtual void OnDieLeaf();                                    // slot 25, 0x0056E290
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode(); // slot 26, 0x0084FF90
    virtual void UpdateDesiredPos(C3DVector& desired_pos) = 0;   // slot 27
    virtual bool IsTrackObservedThing() const;                   // slot 28, 0x0056E2A0
    virtual C3DVector GetLookDirection() const;                  // slot 29, 0x0056E2B0
protected:
#ifdef FABLE_RETAIL_NCAMERAMODES_CCAMERAPOINTMODEBASE_DTOR_INLINE
    virtual ~CCameraPointModeBase() {}                           // 0x0056E2D0, expanded in the deleting destructor 0x0056E2F0
#else
    virtual ~CCameraPointModeBase();                             // 0x0056E2D0
#endif
    CIntelligentPointer<const CThing> PCameraPoint;              // +0xa4
    C3DVector Pos;                                               // +0xac
    float FOV;                                                   // +0xb8
    bool CutInto;                                                // +0xbc
    bool CutOutOf;                                               // +0xbd
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CCameraPointModeBase) == 0xc0);
#endif
