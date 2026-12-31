#ifdef FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#ifndef FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPON_H
#define FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPON_H
// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
#include "engine/NCameraModes_CBase.h"
namespace NCameraModes {
class CProjectileWeapon : public CBase {
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0087B5F0
    virtual void Update();                                       // slot 1, 0x00879900
    virtual void OnInit();                                       // slot 21, 0x00878F50
    virtual void OnDie();                                        // slot 22, 0x00878B40
    virtual bool IsFinished() const;                             // slot 13, 0x0087B600
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x0087B610
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x0087B620
    virtual float GetDefaultFOV() const;                         // slot 18, 0x0087B630
    CProjectileWeapon(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def, float max_zoom_in_fov, float min_zoom_in_fov);   // 0x00879620
private:
#ifdef FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_SETSHOTFIRED_ONE
public:
    void SetShotFired();                                         // opt-in (rows 0x00698470, 0x00878B00): both PDBs, 0x00878B00. Declaration only.
private:
#endif
    long ShotFiredTimer;                                         // +0xa4
    bool Finished;                                               // +0xa8
    C3DVector XAxis, YAxis, ZAxis;                               // +0xa9 (C3DVector is byte-packed)
    float Phi, HeightParam, DeltaPhi, DeltaHeightParam;          // +0xd0
    float LockDeltaPhi, LockDeltaHeightParam, DeltaLockDeltaPhi, DeltaLockDeltaHeightParam;   // +0xe0
    std::vector<C3DVector> Attractors;                           // +0xf0
    const float MaxZoomInFOV, MinZoomInFOV;                      // +0xfc
    float ZoomInFOV;                                             // +0x104
};
}
FABLE_STATIC_ASSERT_AT(30, sizeof(NCameraModes::CProjectileWeapon) == 0x108);
#endif
#else
#ifndef FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPON_H
#define FABLE_ENGINE_NCAMERAMODES_CPROJECTILEWEAPON_H
#ifdef FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#include "engine/NCameraModes_CBase.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
class CGameCameraManager;
namespace NCameraModes {
class CProjectileWeapon : public CBase {
public:
 CProjectileWeapon(CGameCameraManager&,const CDefPointer<const CCameraModeDef>&,float,float);
#ifdef FABLE_RETAIL_CPROJECTILEWEAPON_STATREGISTERMODE
 // Opt-in (pass 33 rows kit g16, row 0x00878A50): Ego_r.pdb / FableWin.pdb ?StatRegisterMode@CProjectileWeapon@NCameraModes@@SIXXZ
 // (public static __fastcall), called by CGameCameraManager's constructor 0x0069AE80 (its landed binding). Declaration only.
 static void FABLE_FASTCALL StatRegisterMode();
#endif
#ifdef FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
 virtual void Update();
private:
#ifdef FABLE_RETAIL_CPROJECTILEWEAPON_INVERTY_PASS28
 // Ego_d PUB32 and FableWin PUB32/GDATA32 at 04AC5B41; retail reads byte 013BAF98 before negating the vertical input.
 static bool InvertY;
#endif
 void SetUpParams();
 C3DVector GetBaseOffset() const;
 C3DVector GetCamPosOffsetXY(float p0) const;
 C3DVector GetLookDirectionXYFromParams(float p0, float p1) const;
 float GetPhiForPosition(const C3DVector & p0) const;
 float GetPhiForTargetedThing(const CThing & p0) const;
 float GetHeightParamForTargetedThingWithPhi(const CThing & p0, float p1) const;
#endif
private:
 C3DVector GetPosFromParams(float,float)const;
 C3DVector GetLookDirectionFromParams(float,float)const;
 float GetHeightParamForPostionWithPhi(const C3DVector&,float)const;
 long ShotFiredTimer; // +a4
 bool Finished; // +a8
 // Original C3DVector members have byte alignment (raw PDB +cd,+d9,+e5;
 // retail +a9,+b5,+c1). Opaque original storage avoids introducing packing.
 C3DVector XAxis;
 C3DVector YAxis;
 C3DVector ZAxis;
 float Phi,HeightParam,DeltaPhi,DeltaHeightParam,LockDeltaPhi,LockDeltaHeightParam,DeltaLockDeltaPhi,DeltaLockDeltaHeightParam;
 std::vector<C3DVector> Attractors; // vector<C3DVector> +f0
 const float MaxZoomInFOV,MinZoomInFOV;
 float ZoomInFOV;
};
}
FABLE_STATIC_ASSERT_AT(29,sizeof(NCameraModes::CProjectileWeapon)==0x108);
#endif // FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#endif
#endif // FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
