#ifndef FABLE_ENGINE_NCAMERAMODES_CBASE_H
#define FABLE_ENGINE_NCAMERAMODES_CBASE_H
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#include "rebuild_abi.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NCameraModes_CPhysicsState.h"
#include "engine/C2DVector.h"
class CCameraModeDef; class CGameCameraManager; class CThingGameObject; class CWorld; class CCamera; class CEnginePrimitivePrepareInfo;
namespace NCameraModes {
class CSubComponentBase; class CBaseInit; class CTools; enum EMode; enum ESubComponentType;
class CBase {
public:
 CBase(const NCameraModes::CBase & p0);
 CBase(CGameCameraManager & p0, const CDefPointer<CCameraModeDef const > & p1);
 virtual ~CBase();
 virtual void Update() = 0;
 virtual NCameraModes::EMode GetModeType() const = 0;
 virtual void OnCameraInsideObservedThing();
 void Init();
 void Die();
 virtual bool IsUseRightStickLookAround() const;
 virtual void PreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo & p0) const;
 virtual bool IsShortenOnOcclusion() const;
 virtual bool IsRaiseUpOnHeroNearby() const;
 virtual bool IsStretchAroundHero() const;
 virtual bool IsAvoidLandscape() const;
 virtual bool IsFOVChange() const;
 virtual bool IsTrackMeleeOpponents() const;
 virtual bool IsTrackMeleeOpponentsAutoFOVChange() const;
 virtual bool IsFinished() const;
 virtual bool IsStringAndCage() const;
 virtual float GetObservedThingCurrentMeshHeight() const;
 virtual void Recentre();
 void SetRightStickLookAround(const C2DVector & p0);
 void SetLeftStickLookAround(const C2DVector & p0);
 void Reset();
 void UpdateTrackMeleeOpponents(const C3DVector & p0, C3DVector & p1) const;
 void FrameUpdate();
 void TransferPersistantBaseData(const NCameraModes::CBase & p0);
 bool HasSubComponent(NCameraModes::ESubComponentType p0);
 CCountedPointer<NCameraModes::CSubComponentBase> GetSubComponent(NCameraModes::ESubComponentType p0);
 void AddSubComponent(CCountedPointer<NCameraModes::CSubComponentBase> p0, bool p1);
 void RemoveSubComponent(NCameraModes::ESubComponentType p0);
 virtual void UpdateSubComponents();
 void TransferSubComponentsFrom(const NCameraModes::CBase & p0);
 const CThingGameObject * GetObservedThing() const;
 const NCameraModes::CPhysicsState & GetGoToPhase() const;
#ifdef FABLE_RETAIL_NCAMERAMODES_CPHYSICSLEAF_CONSTRUCTOR   // opt-in (kit C_CAMTAB_1): expanded in the constructors of CPhysicsLeaf
 NCameraModes::CPhysicsState & GetGoToPhase() { return GoTo; }
#else
 NCameraModes::CPhysicsState & GetGoToPhase();
#endif
 void SetGoToPhase(const NCameraModes::CPhysicsState & p0);
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_LOOKATPHASE_INLINE
 // wf16 opt-in (row 0x00803D60 CTCTargetingPlayer::UpdateProjectileTargeting): GetLookAtPhase inline in retail (the row reads
 // LookAt.Position at mode +0x10 in place: `mov eax,[mgr+98h] ; fld [eax+18h] ; add eax,10h`).
 const NCameraModes::CPhysicsState & GetLookAtPhase() const { return LookAt; }
 NCameraModes::CPhysicsState & GetLookAtPhase() { return LookAt; }
#else
 const NCameraModes::CPhysicsState & GetLookAtPhase() const;
 NCameraModes::CPhysicsState & GetLookAtPhase();
#endif
 void SetLookAtPhase(const NCameraModes::CPhysicsState & p0);
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_GETPOSITION_INLINE
 // wf10 opt-in (row 0x006992A0): Ego_r.pdb ?GetPosition@CBase@NCameraModes@@QBEABVC3DVector@@XZ, inline in retail
 // (CGameCameraManager::PreparePrimitivesForRendering reads GoTo.Position at mode +0x54 in place).
 const C3DVector & GetPosition() const { return GoTo.Position; }
#else
 const C3DVector & GetPosition() const;
#endif
 #ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
 // Opt-in (hand4a, row 0x0087BD70 CRotateAround::Update): FableWin.pdb ?SetPosition@CBase@NCameraModes@@QAEXABVC3DVector@@@Z
 // (debug 0x02200060: GoTo.Position = p, three dwords) and ?SetObservedPos@..QAEXABVC3DVector@@@Z (0x0283A030: LookAt.Position = p),
 // inline in retail (the row stores mode +0x54 and +0x10 in place).
 void SetPosition(const C3DVector & p0) { GoTo.Position = p0; }
#else
 void SetPosition(const C3DVector & p0);
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_GETOBSERVEDPOS_INLINE
 // Retail opt-in (Codex pass 24): FableWin 0x022035B0 and Ego_d Camera_Manager.obj identify this inline getter.
 // The 0x00697F80 expansion copies LookAt.Position from +0x10.
 const C3DVector & GetObservedPos() const { return LookAt.Position; }
#else
 const C3DVector & GetObservedPos() const;
#endif
 #ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
 void SetObservedPos(const C3DVector & p0) { LookAt.Position = p0; }
#else
 void SetObservedPos(const C3DVector & p0);
#endif
#ifdef FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
 void SetFOV(float fov) { CameraFOV = fov; }
#else
 void SetFOV(float p0);
#endif
#ifndef FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS // agentFAM04 (2026-11-11)
 float GetFOV() const;
#else // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
 // agentFAM04 (2026-11-11): Ego_r.pdb ?GetFOV@CBase@NCameraModes@@QBEMXZ, inline in retail (CRotateAround::GetDefaultFOV 0x0087BD40 reads CameraFOV +0x84 in place).
 float GetFOV() const { return CameraFOV; }
#endif // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#ifdef FABLE_RETAIL_SCRIPT_MODULE_SPLINE_UPDATE
 void SetRollAngle(float value) { RollAngle = value; }
#else
 void SetRollAngle(float p0);
#endif
#ifndef FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS // agentFAM04 (2026-11-11)
 float GetRollAngle() const;
#else // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
 // agentFAM04 (2026-11-11): inline in retail (CRotateAround / CZTargetNew::GetDefaultRollAngle 0x0087BD50 / 0x00871E80 read RollAngle +0x88 in place).
 float GetRollAngle() const { return RollAngle; }
#endif // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
 void SetObservedPositionZOffset(float p0);
#ifndef FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS // agentFAM04 (2026-11-11)
 float GetObservedPositionZOffset() const;
#else // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
 // agentFAM04 (2026-11-11): inline in retail (GetDefaultObservedPositionZOffset 0x0087BD60 / 0x00871E90 read +0x8c in place).
 float GetObservedPositionZOffset() const { return ObservedPositionZOffset; }
#endif // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#ifndef FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS // agentFAM04 (2026-11-11)
 const CDefPointer<CCameraModeDef const > & GetCameraModeDef() const;
#else // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
 // agentFAM04 (2026-11-11): inline in retail (CBase::GetDefaultRollAngle 0x0084D7A0 reads the def pointer +0x44 in place).
 const CDefPointer<CCameraModeDef const > & GetCameraModeDef() const { return PCameraModeDef; }
#endif // FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
 virtual float GetDefaultFOV() const;
 virtual float GetDefaultRollAngle() const;
 virtual float GetDefaultObservedPositionZOffset() const;
 void SetDefaultFOV(float p0);
 void SetDefaultRollAngle(float p0);
 void SetDefaultObservedPositionZOffset(float p0);
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_BASEINIT_FRIEND_ONE
 friend class CBaseInit;   // opt-in (row 0x0084D270 CBaseInit::AllocMain, which stores the three defaults in place)
#endif
 unsigned long * GetPWorldSeed() const;
 #ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_VIEWOCCLUDED_INLINE
 // Opt-in (hand4a, row 0x0087BD70): FableWin.pdb ?IsCameraViewPosOccluded@CBase@NCameraModes@@QBE_NXZ (debug 0x021FE230 returns
 // ViewOccluded), inline in retail (the row tests mode +0xA0 in place).
 bool IsCameraViewPosOccluded() const { return ViewOccluded; }
#else
 bool IsCameraViewPosOccluded() const;
#endif
protected:
 void AddAttractorGoTo(const C3DVector & p0, float p1);
 void AddIncidentalAttractorGoTo(const C3DVector & p0, float p1);
 void AddAttractorLookAt(const C3DVector & p0, float p1);
 void AddIncidentalAttractorLookAt(const C3DVector & p0, float p1);
 virtual void OnInit() = 0;
 virtual void OnDie() = 0;
 virtual void OnReset();
 void UpdateCameraStretchAroundHero(C3DVector & p0, C3DVector & p1) const;
 void UpdateCameraOcclusion(C3DVector & p0);
 bool IsCameraOcclusionFromTo(const C3DVector & p0, const C3DVector & p1, C3DVector & p2) const;
 void UpdateFixLookDirection(const C3DVector & p0, const C3DVector & p1, C3DVector & p2, float p3) const;
 void UpdateRaiseUp(C3DVector & p0) const;
 void SetGoToCullPhysics(bool p0);
 CGameCameraManager & GetCameraManager() { return CameraManager; }
 const CGameCameraManager & GetCameraManager() const { return CameraManager; }
 const NCameraModes::CTools & GetCamTools() const;
 const CWorld & GetWorld() const;
 void SetCameraModeDef(const CDefPointer<CCameraModeDef const > & p0);
#ifdef FABLE_RETAIL_PCMOUSELOOK_PASS24
 const C2DVector & GetRightStickVector() const { return RightStickVector; }
#else
 const C2DVector & GetRightStickVector() const;
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER_INPUT
 // Retail opt-in (Codex pass23): FableWin original accessor and native0085c490 read LeftStickVector at+98.
 const C2DVector & GetLeftStickVector() const { return LeftStickVector; }
#else
 const C2DVector & GetLeftStickVector() const;
#endif
 CCamera & GetCamera();
 const CCamera & GetCamera() const;
 float DefaultFOV;
 float DefaultRollAngle;
 float DefaultObservedPositionZOffset;
 NCameraModes::CPhysicsState LookAt;
private:
 CGameCameraManager & CameraManager;
 CDefPointer<CCameraModeDef const > PCameraModeDef;
 std::vector<CCountedPointer<NCameraModes::CSubComponentBase>,std::allocator<CCountedPointer<NCameraModes::CSubComponentBase> > > SubComponents;
 NCameraModes::CPhysicsState GoTo;
 float CameraFOV;
 float RollAngle;
 float ObservedPositionZOffset;
 C2DVector RightStickVector;
 C2DVector LeftStickVector;
 bool ViewOccluded;
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual void OnCameraInsideObservedThing();  // slot 3, 0x0056E150
public:
    virtual bool IsUseRightStickLookAround() const;  // slot 4, 0x0056E160
public:
    virtual bool IsShortenOnOcclusion() const;  // slot 6, 0x0056E170
public:
    virtual bool IsAvoidLandscape() const;  // slot 9, 0x0056E180
public:
    virtual bool IsFOVChange() const;  // slot 10, 0x0056E190
public:
    virtual bool IsTrackMeleeOpponents() const;  // slot 11, 0x0056E1A0
public:
    virtual bool IsFinished() const;  // slot 13, 0x0056E1B0
public:
    virtual bool IsStringAndCage() const;  // slot 14, 0x0056E1C0
public:
    virtual void Recentre();  // slot 16, 0x0056E1D0
public:
#endif
};
FABLE_STATIC_ASSERT_AT(168, sizeof(CBase)==0xa4);
}

#else
// NCameraModes::CBase -- root of the game-camera modes (hand-written, chunk 725; new header).
// RTTI .?AVCBase@NCameraModes@@, vtable 0x0124DD74: slot 0 the deleting destructor 0x0056E1F0, slots 1 and 2 _purecall,
// slots 3.. base bodies (0x0056E150 ..), 21 OnInit, 22 OnDie (CProjectileWeapon 0x00878F50 / 0x00878B40). Only slots 0-2 are
// modelled here:
//   1 Update()                    -- CProjectileWeapon slot 1 0x00879900 (FableWin ?Update@CProjectileWeapon@NCameraModes@@UAEXXZ;
//                                    OnInit 0x00878F50 tail-jumps through [vtbl+4]).
//   2 GetModeType() const         -- 21 overrides ?GetModeType@<Mode>@NCameraModes@@UBE?AW4EMode@2@XZ in FableWin.pdb; CProjectileWeapon's
//                                    0x0087B5F0 is `mov eax,0Fh ; ret`; CGameCameraManager::GetCameraModeType 0x00697AB0 /
//                                    HasCameraMode 0x00697AC0 call it on CurrentMode.
// EMode is forward-declared (MS extension, as CNavigatorBase.h's ENavigatorReturn): no row yet needs its enumerators.
// Members are not modelled (Ego_r: CBase sizeof 0x4 as the TPI flattens it; the retail mode data sit in the derived modes).
#include "rebuild_abi.h"
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_MEMBERS
class CGameCameraManager;
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_STRING_CAGE
#include "engine/C2DVector.h"
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
#include "engine/NCameraModes_CPhysicsState.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
class CCameraModeDef;
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_GETOBSERVEDTHING
class CThingGameObject;
#endif
namespace NCameraModes {
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
class CSubComponentBase;
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_STRING_CAGE
class CTools;
#endif
enum EMode;
class CBase {
public:
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_GETOBSERVEDTHING
    // Opt-in (NF202, 2026-11-20, q12240, row 0x00871D30): Ego_r.pdb 0x00846960 + FableWin.pdb 0x02883590
    // ?GetObservedThing@CBase@NCameraModes@@QBEPBVCThingGameObject@@XZ (public const, out of line at 0x0084F1B0; the CYLINDER branch
    // above declares the same member). Declaration only.
    const CThingGameObject* GetObservedThing() const;                    // 0x0084F1B0
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_POSITION
    // Original FableWin021f6030 / Ego_r original const reference accessor.
    const C3DVector& GetPosition() const;
#endif
    virtual ~CBase();                                    // slot 0
    virtual void Update() = 0;                           // slot 1
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_LOOKAROUND
    // Both original PDB complete vtables: original slots3 and4.
    virtual EMode GetModeType() const = 0;
    virtual void OnCameraInsideObservedThing();
    virtual bool IsUseRightStickLookAround()const;
#else
    virtual EMode GetModeType() const = 0;
#endif
               // slot 2
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_FRAMEUPDATE
    // NF157 opt-in (PRIORITY q3987, row 0x0069B790 CGameCameraManager::Update): Ego_r.pdb 0x008459B0 / FableWin.pdb 0x02883CC0
    // ?FrameUpdate@CBase@NCameraModes@@QAEXXZ (public, non-virtual), out of line at 0x0084DC10 (parked self row; landed 0x00873DB0 binds
    // this spelling). Declaration only; no layout change.
    void FrameUpdate();                                  // 0x0084DC10
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_MEMBERS
    // Per-TU opt-in (chunk 767, row 0x0084D2B0): the leading retail data members, from Ego_r.pdb struct_layouts_egor.tsv "CBase"
    // (the 200-byte camera-mode record: DefaultFOV / DefaultRollAngle / DefaultObservedPositionZOffset / LookAt / CameraManager ...)
    // with retail STLport sizes: CPhysicsState is 0x30 bytes in retail (two 4-byte lists, donor 0x40), so CameraManager sits at +0x40
    // (GetPWorldSeed 0x0084D2B0 reads [ecx+40h]). Ego_r.pdb ?GetPWorldSeed@CBase@NCameraModes@@QBEPAKXZ.
    unsigned long* GetPWorldSeed() const;                // 0x0084D2B0
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_STRING_CAGE
protected:
#endif
    float               DefaultFOV;                      // +0x04
    float               DefaultRollAngle;                // +0x08
    float               DefaultObservedPositionZOffset;  // +0x0c
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
    CPhysicsState LookAt;
#else
    unsigned char       LookAt[0x30];                    // +0x10 CPhysicsState (retail 0x30)
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_STRING_CAGE
    // Retail opt-in (Codex pass 17): full original suffix, container sizes adjusted to native STLport.
    const CTools& GetCamTools() const;
private:
    CGameCameraManager& CameraManager;                   // +0x40
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
    CDefPointer<const CCameraModeDef> PCameraModeDef;
#else
    unsigned char PCameraModeDef[4];                     // +0x44 CDefPointer<const CCameraModeDef>
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
    std::vector<CCountedPointer<CSubComponentBase> > SubComponents;
#else
    unsigned char SubComponents[12];                    // +0x48 vector<CCountedPointer<CSubComponentBase> >
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
    CPhysicsState GoTo;
#else
    unsigned char GoTo[48];                              // +0x54 CPhysicsState
#endif
    float CameraFOV,RollAngle,ObservedPositionZOffset;    // +0x84
    C2DVector RightStickVector,LeftStickVector;           // +0x90
    bool ViewOccluded;                                  // +0xa0
#else
    CGameCameraManager* CameraManager;                   // +0x40
#endif
#endif
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
    virtual void OnCameraInsideObservedThing();  // slot 3, 0x0056E150
public:
    virtual bool IsUseRightStickLookAround() const;  // slot 4, 0x0056E160
public:
    virtual bool IsShortenOnOcclusion() const;  // slot 6, 0x0056E170
public:
    virtual bool IsAvoidLandscape() const;  // slot 9, 0x0056E180
public:
    virtual bool IsFOVChange() const;  // slot 10, 0x0056E190
public:
    virtual bool IsTrackMeleeOpponents() const;  // slot 11, 0x0056E1A0
public:
    virtual bool IsFinished() const;  // slot 13, 0x0056E1B0
public:
    virtual bool IsStringAndCage() const;  // slot 14, 0x0056E1C0
public:
    virtual void Recentre();  // slot 16, 0x0056E1D0
public:
#endif
};
#ifdef FABLE_RETAIL_NCAMERAMODES_CBASE_TYPED_COMPOSITES
FABLE_STATIC_ASSERT_AT(290, sizeof(CBase)==0xa4);
#endif
} // namespace NCameraModes
#endif // FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#endif // FABLE_ENGINE_NCAMERAMODES_CBASE_H
