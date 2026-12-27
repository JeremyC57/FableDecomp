#ifndef FABLE_ENGINE_NCAMERAMODES_CFIXEDDOLLY_H
#define FABLE_ENGINE_NCAMERAMODES_CFIXEDDOLLY_H
// Retail camera-mode class (kit C_CAMTAB_1, 2026-12-25): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CCameraPointModeBase.h"
namespace NCameraModes {
class CFixedDolly : public CCameraPointModeBase {
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0069DF30
    virtual void OnInitLeaf();                                   // slot 24, 0x0087B6F0
    virtual void OnDieLeaf();                                    // slot 25, 0x0069DF40
    virtual void UpdateDesiredPos(C3DVector& desired_pos);       // slot 27, 0x0087B690
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode(); // slot 26, 0x0087B770
    CFixedDolly(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, const CThing& camera_point);
    virtual ~CFixedDolly() {}                                    // expanded in the deleting destructor 0x0069DF50
private:
    C3DVector DollyVector;                                       // +0xc0
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CFixedDolly) == 0xcc);
#endif
