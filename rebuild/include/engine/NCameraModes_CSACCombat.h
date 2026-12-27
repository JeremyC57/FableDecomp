#ifndef FABLE_ENGINE_NCAMERAMODES_CSACCOMBAT_H
#define FABLE_ENGINE_NCAMERAMODES_CSACCOMBAT_H
// Retail camera-mode class (kit C_CAMTAB_1, 2026-12-25): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CStringAndCageBase.h"
namespace NCameraModes {
class CSACCombat : public CStringAndCageBase {
public:
    CSACCombat(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, float string_length, float cage_radius,
        float height_offset, bool auto_go_behind, float auto_go_behind_time, float default_fov);   // 0x008733D0
    virtual EMode GetModeType() const;                           // slot 2, 0x00873440
    virtual float GetDefaultFOV() const;                         // slot 18, 0x00873450
protected:
    virtual void SetUpPhysics();                                 // slot 26, 0x008732D0
    virtual void SetSACPosition(const C3DVector& pos);           // slot 30, 0x00871E60
    virtual bool IsAutoGoBehind() const;                         // slot 28, 0x00873460
    virtual float GetAutoGoBehindTime() const;                   // slot 29, 0x00873470
    virtual bool IsDriftToMaxStringLength() const;               // slot 31, 0x00873480
private:
    bool AutoGoBehind;                                           // +0xc8
    float AutoGoBehindTime;                                      // +0xcc
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CSACCombat) == 0xd0);
#endif
