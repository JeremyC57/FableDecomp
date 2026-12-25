#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CFIRSTPERSON_H
#define FABLE_ENGINE_NCAMERAMODES_CFIRSTPERSON_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
#include "engine/NCameraModes_CBaseInit.h"
namespace NCameraModes {
class CFirstPerson : public CBase {
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x00873AC0
    CFirstPerson(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) : CBase(cam_man, cam_mode_def) {}
    class CFirstPersonInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) const;   // 0x008738F0
    };
    virtual void OnInit();                                       // slot 21, 0x008735D0
    virtual void Update();                                       // slot 1, 0x00873690
    virtual void OnDie();                                        // slot 22, 0x008735B0
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x00873AD0
private:
    float OffsetHeight;                                          // +0xa4
    float CylinderRadius;                                        // +0xa8
    C3DVector Base;                                              // +0xac
    C3DVector PrincipleAxis;                                     // +0xb8
    float Theta;                                                 // +0xc4
    float Phi;                                                   // +0xc8
    C2DVector RSVector;                                          // +0xcc
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CFirstPerson) == 0xd4);
#endif
#else
#ifdef FABLE_RETAIL_CAMERA_FIRST_PERSON_PASS33
#ifndef FABLE_ENGINE_NCAMERAMODES_CFIRSTPERSON_H
#define FABLE_ENGINE_NCAMERAMODES_CFIRSTPERSON_H
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CFirstPerson : public CBase {
public:
    virtual void Update();
    virtual EMode GetModeType() const;
    virtual bool IsRaiseUpOnHeroNearby() const;
    virtual void OnInit();
    virtual void OnDie();
private:
    float OffsetHeight;
    float CylinderRadius;
    C3DVector Base;
    C3DVector PrincipleAxis;
    float Theta;
    float Phi;
    C2DVector RSVector;
};
}
#endif

#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
