#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CMOVEONCYLINDER_H
#define FABLE_ENGINE_NCAMERAMODES_CMOVEONCYLINDER_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CMoveOnCylinder : public CBase {
public:
    CMoveOnCylinder(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) : CBase(cam_man, cam_mode_def) {}
    virtual EMode GetModeType() const;                           // slot 2, 0x00637800
    virtual void OnInit();                                       // slot 21, 0x0085C7D0
    virtual void Update();                                       // slot 1, 0x0085C470
    virtual void OnDie();                                        // slot 22, 0x0085C450
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x00637810
    virtual bool IsStretchAroundHero() const;                    // slot 8, 0x00637820
private:
    C3DVector AxisX, AxisY, AxisZ;                               // +0xa4
    float Theta;                                                 // +0xc8
    float HeightParam;                                           // +0xcc
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CMoveOnCylinder) == 0xd0);
#endif
#else
#ifndef FABLE_ENGINE_NCAMERAMODES_CMOVEONCYLINDER_H
#define FABLE_ENGINE_NCAMERAMODES_CMOVEONCYLINDER_H
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CMoveOnCylinder : public CBase {
public:
 static NCameraModes::CBaseInit * FABLE_FASTCALL StatAlloc();
 CMoveOnCylinder(const NCameraModes::CMoveOnCylinder & p0);
 CMoveOnCylinder(CGameCameraManager & p0, const CDefPointer<CCameraModeDef const > & p1);
 static NCameraModes::EMode FABLE_FASTCALL StatGetModeType();
 virtual NCameraModes::EMode GetModeType() const;
 virtual void OnInit();
 virtual void Update();
 virtual void OnDie();
 virtual bool IsRaiseUpOnHeroNearby() const;
 virtual bool IsStretchAroundHero() const;
private:
 C3DVector AxisX;
 C3DVector AxisY;
 C3DVector AxisZ;
 float Theta;
 float HeightParam;
public:
 virtual ~CMoveOnCylinder();
};
FABLE_STATIC_ASSERT_AT(26, sizeof(CMoveOnCylinder)==0xd0);
}
#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
