#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CPCMOUSELOOK_H
#define FABLE_ENGINE_NCAMERAMODES_CPCMOUSELOOK_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CPCMouseLook : public CBase {
public:
    CPCMouseLook(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def);   // 0x00874E00
    virtual EMode GetModeType() const;                           // slot 2, 0x00874E50
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x00874E60
    virtual void OnInit();                                       // slot 21, 0x00874790
    virtual void Update();                                       // slot 1, 0x00873E10
    virtual void OnDie();                                        // slot 22, 0x00873BB0
    virtual void Recentre();                                     // slot 16, 0x00873BC0
    virtual void OnCameraInsideObservedThing();                  // slot 3, 0x00873DB0
private:
    class CRandomPacketOfVariablesDefiningTheCameraState {
    public:
        float AngleXY;
        float AngleUpDown;
        float DollyLength;
        float DeltaAngleXY;
        long RecentreTimer;
        C3DVector ViewPosOffset;
    };
    std::list<C2DVector> MouseInputs;                            // +0xa4
    C3DVector AxisX, AxisY, AxisZ;                               // +0xa8
    CRandomPacketOfVariablesDefiningTheCameraState StateCurrent; // +0xcc
    CRandomPacketOfVariablesDefiningTheCameraState StateLast;    // +0xec
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CPCMouseLook) == 0x10c);
#endif
#else
#ifndef FABLE_ENGINE_NCAMERAMODES_CPCMOUSELOOK_H
#define FABLE_ENGINE_NCAMERAMODES_CPCMOUSELOOK_H

#ifdef FABLE_RETAIL_PCMOUSELOOK_PASS24
#include "engine/NCameraModes_CBase.h"

namespace NCameraModes {
#ifdef FABLE_RETAIL_PCMOUSELOOK_GETMODE_PASS26
enum EMode { CAMERA_MODE_PC_MOUSE_LOOK = 17 };
#endif
class CPCMouseLook : public CBase {
public:
#ifdef FABLE_RETAIL_PCMOUSELOOK_GETMODE_PASS26
    static EMode FABLE_FASTCALL StatGetModeType() {return CAMERA_MODE_PC_MOUSE_LOOK;}
#endif
    CPCMouseLook(CGameCameraManager&, const CDefPointer<const CCameraModeDef>&);
    virtual ~CPCMouseLook();
    virtual void Update();
    virtual EMode GetModeType() const;
    virtual void OnCameraInsideObservedThing();
    virtual bool IsShortenOnOcclusion() const;
protected:
#ifdef FABLE_RETAIL_PCMOUSELOOK_VIRTUAL_ACCESS_PASS26
public:
#endif
    virtual void OnInit();
#ifdef FABLE_RETAIL_PCMOUSELOOK_VIRTUAL_ACCESS_PASS26
protected:
#endif
    virtual void OnDie();
#ifdef FABLE_RETAIL_PCMOUSELOOK_VIRTUAL_ACCESS_PASS26
public:
#endif
    void Recentre();
private:
    struct CRandomPacketOfVariablesDefiningTheCameraState {
        float AngleXY;
        float AngleUpDown;
        float DollyLength;
        float DeltaAngleXY;
        long RecentreTimer;
        C3DVector ViewPosOffset;
    };
    std::list<C2DVector> MouseInputs;
    C3DVector AxisX;
    C3DVector AxisY;
    C3DVector AxisZ;
    CRandomPacketOfVariablesDefiningTheCameraState StateCurrent;
    CRandomPacketOfVariablesDefiningTheCameraState StateLast;
};
}
FABLE_STATIC_ASSERT_AT(37, sizeof(NCameraModes::CPCMouseLook) == 0x10c);
#endif
#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
