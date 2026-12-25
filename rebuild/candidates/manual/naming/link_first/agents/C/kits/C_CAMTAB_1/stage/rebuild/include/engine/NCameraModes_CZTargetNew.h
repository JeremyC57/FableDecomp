#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CZTARGETNEW_H
#define FABLE_ENGINE_NCAMERAMODES_CZTARGETNEW_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/NCameraModes_CBaseInit.h"
class CThing;
namespace NCameraModes {
class CZTargetNew : public CBase {
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x00873390
    CZTargetNew(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) : CBase(cam_man, cam_mode_def) {}
    class CZTargetNewInit : public CBaseInit {
    public:
        virtual CBase* Alloc(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) const;   // 0x00873200
    };
    virtual void OnInit();                                       // slot 21, 0x00872A20
    virtual void OnDie();                                        // slot 22, 0x008733A0
    virtual void Update();                                       // slot 1, 0x00873030
    virtual void UpdateCoordSystem();                            // slot 24, 0x00872EC0
    virtual bool IsFinished() const;                             // slot 13, 0x00871EB0
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x008733B0
    virtual bool IsAvoidLandscape() const;                       // slot 9, 0x008733C0
    virtual bool IsUseRightStickLookAround() const;              // slot 4, 0x00871EA0
    virtual float GetDefaultFOV() const;                         // slot 18, 0x00872480
    virtual float GetDefaultRollAngle() const;                   // slot 19, 0x00871E80
    virtual float GetDefaultObservedPositionZOffset() const;     // slot 20, 0x00871E90
private:
    CIntelligentPointer<const CThing> PTargetedThing;            // +0xa4
    float BaseOffsetXY, BaseHeightOffset, Theta;                 // +0xac
    float DeltaBaseOffsetXY, DeltaBaseHeightOffset, DeltaTheta;  // +0xb8
    float TargetBaseOffsetXY, TargetBaseHeightOffset, StringLengthXY, CageRadius;   // +0xc4
    C3DVector XAxis, YAxis;                                      // +0xd4
    long FramesForTransition;                                    // +0xec
};
}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::CZTargetNew) == 0xf0);
#endif
#else
#ifndef FABLE_ENGINE_NCAMERAMODES_CZTARGETNEW_H
#define FABLE_ENGINE_NCAMERAMODES_CZTARGETNEW_H
#include "engine/NCameraModes_CBase.h"
#include "engine/CIntelligentPointer.h"
class CThing;
namespace NCameraModes {
class CZTargetNew: public CBase {
private:
    CIntelligentPointer<const CThing> PTargetedThing;
    float BaseOffsetXY, BaseHeightOffset, Theta;
    float DeltaBaseOffsetXY, DeltaBaseHeightOffset, DeltaTheta;
    float TargetBaseOffsetXY, TargetBaseHeightOffset, StringLengthXY, CageRadius;
    C3DVector XAxis, YAxis;
    long FramesForTransition;
    C3DVector GetCameraPosition();
};
}
#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
