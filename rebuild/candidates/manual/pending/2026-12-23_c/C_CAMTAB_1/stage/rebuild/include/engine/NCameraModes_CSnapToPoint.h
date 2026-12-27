#ifndef FABLE_ENGINE_NCAMERAMODES_CSNAPTOPOINT_H
#define FABLE_ENGINE_NCAMERAMODES_CSNAPTOPOINT_H
// Retail camera-mode class (kit C_CAMTAB_1, 2026-12-25): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CCameraPointModeBase.h"
namespace NCameraModes {
class CSnapToPoint : public CCameraPointModeBase {
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0056E380
    virtual void OnInitLeaf();                                   // slot 24, 0x00850700
    virtual void OnDieLeaf();                                    // slot 25, 0x0056E390
    virtual void UpdateDesiredPos(C3DVector& desired_pos);       // slot 27, 0x008506E0
    virtual bool IsTrackObservedThing() const;                   // slot 28, 0x0056E3A0
    virtual C3DVector GetLookDirection() const;                  // slot 29, 0x0056E3B0
    CSnapToPoint(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& camera_point);
    virtual ~CSnapToPoint() {}                                   // expanded in the deleting destructor 0x0056E3E0
private:
    bool TrackThing;                                             // +0xc0
    C3DVector LookDirection;                                     // +0xc1
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CSnapToPoint) == 0xd0);
#endif
