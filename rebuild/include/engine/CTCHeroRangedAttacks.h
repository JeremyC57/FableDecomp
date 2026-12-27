#ifndef FABLE_ENGINE_CTCHERORANGEDATTACKS_H
#define FABLE_ENGINE_CTCHERORANGEDATTACKS_H
#ifdef FABLE_RETAIL_FIRE_RANGED_WEAPON
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CMainGameComponent.h"
class CHeroCombatDef;class CThingCreatureBase;
class CTCHeroRangedAttacks:public CTCBase{
public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_HERO_RANGED_ATTACKS;}
 virtual ETCInterfaceType GetInterfaceType() const;
 static CTCBase * FABLE_FASTCALL Alloc(CThing & p0);
#ifdef FABLE_RETAIL_CTCHERORANGEDATTACKS_CLASSTYPENAME   // opt-in (rows 0x004D4A30, 0x0078AF50): retail expands it in the class-name virtual; its copy is 0x004D4A30
 static CCharString FABLE_FASTCALL StatGetClassTypeName(){return CCharString("CTCHeroRangedAttacks",-1);}
#else
 static CCharString FABLE_FASTCALL StatGetClassTypeName();
#endif
 virtual CCharString GetClassTypeName() const;
 CTCHeroRangedAttacks(const CTCHeroRangedAttacks & p0);
 CTCHeroRangedAttacks(CThing & p0);
 virtual void OnCreate();
 virtual void FrameUpdate();
 virtual bool HasFrameUpdate() const;
 void AttemptToLoadRangedWeapon();
 void AttemptToFireRangedWeapon();
 void ContinueAimingRangedWeapon();
 void CancelAimingWeapon();
 void SetButtonPressure(float p0);
 void SetProjectileTargetingLock(float p0);
 void SetProjectileTargetingZoomDelta(float p0);
 void ResetProjectileTargetingZoomParameter();
 void IncrementProjectileWeaponMode();
 void ResetProjectileWeaponMode();
 void SetBowDrawbackSoundID(unsigned long p0);
 bool IsAimingRangedWeapon() const;
#ifdef FABLE_RETAIL_CTCHERORANGEDATTACKS_STATE_INLINE   // opt-in (row 0x0068EB20): both PDBs; Fable.exe has no copy and reads +0x17 and +0x14 in place
 bool IsLoadingRangedWeapon() const { return Loading; }
 bool IsInProcessOfFiringRangedWeapon() const { return FireCycleInProgress; }
#else
 bool IsLoadingRangedWeapon() const;
 bool IsInProcessOfFiringRangedWeapon() const;
#endif
#ifdef FABLE_RETAIL_PROJECTILE_PRESSURE_PASS28
 bool IsProjectileTargetingZLock() const { return GetProjectileTargetingZLockPressure() > 0.0f; }
#else
 bool IsProjectileTargetingZLock() const;
#endif
#ifdef FABLE_RETAIL_PROJECTILE_PRESSURE_PASS28
 float GetProjectileTargetingZLockPressure() const { return ProjectileWeaponZLockPressure; }
#else
 float GetProjectileTargetingZLockPressure() const;
#endif
 bool IsUsingProjectileTargetingAnalogueZoom() const;
 float GetProjectileTargetingZoomParameter() const;
 float GetProjectileWeaponFirstPersonTargetingModeZoomFOV() const;
 bool IsToUseFirstPersonTargetingMode() const;
 bool IsAtMaxPullBack() const;
#ifdef FABLE_RETAIL_CTCHERORANGEDATTACKS_GETSHOTBUILDUPTIME_OUT_OF_LINE
 // Retail and Ego_d define it out of line in tc_hero_ranged_attacks.cpp (0x00789A60; Ego_d lines 751-753, no local), after FrameUpdate;
 // a row that needs the body supplies the landed 0x00789A60 text in its own TU.
 float GetShotBuildupTime() const;
#else
 float GetShotBuildupTime()const{double time=AimingTimer;return time/CMainGameComponent::GetConstantFPS();}
#endif
 float GetPullBackAmount() const;
 float GetShotAccuracyFraction() const;
 static void FABLE_FASTCALL StatRegisterClass();
private:
 bool InitialiseAiming();
 void LoadRangedWeapon();
 void FireRangedWeapon();
 bool IsAbleToUseRangedWeapon() const;
 CThingCreatureBase * PParentCreature;
 CDefPointer<CHeroCombatDef const > PHeroCombatDef;
 bool FireCycleInProgress;
 bool Aiming;
 bool FireQueued;
 bool Loading;
 long AimingTimer;
 long PullBackTimer;
 float PullBackAmount;
 float Accuracy;
 float DamageMultiplier;
 bool Decapitate;
 long ButtonReleaseCancelTimer;
 float ButtonPressure;
 float LastButtonPressure;
 float ProjectileWeaponZLockPressure;
 float ProjectileWeaponZoomParameter;
 long ProjectileWeaponFirstPersonZoomModeIndex;
 unsigned long BowDrawbackSoundID;
 static float AccuracyOverride;
public:
#ifndef FABLE_RETAIL_CTCHERORANGEDATTACKS_IMPLICIT_DTOR   // opt-in (row 0x0078AFC0): the compiler writes the destructor
 virtual ~CTCHeroRangedAttacks();
#endif
 CTCHeroRangedAttacks & operator=(const CTCHeroRangedAttacks & p0);
};
FABLE_STATIC_ASSERT_AT(74, sizeof(CTCHeroRangedAttacks)==76);
#else
#ifdef FABLE_RETAIL_CTCHERORANGEDATTACKS
// Retail opt-in (chunk 777, row 0x00803540): the polymorphic retail class (vtable 0x0126BAF4, CTCHeroRangedAttacks : CTCBase) with
// the Ego_r.pdb members at their retail offsets (no containers: the PDB offsets hold, as the landed ctor 0x00789BB0 shows) and the
// out-of-line const getters ?GetPullBackAmount@CTCHeroRangedAttacks@@QBEMXZ 0x00789A70 (returns PullBackAmount +0x20) and
// ?GetShotAccuracyFraction@CTCHeroRangedAttacks@@QBEMXZ 0x00789A80 (Accuracy * 0.01f, landed). The interface type is
// TCI_HERO_RANGED_ATTACKS (129: UsingComponents byte +0x30 bit 1). Needs FABLE_RETAIL_CTCBASE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
class CThingCreatureBase;
class CHeroCombatDef;
class CTCHeroRangedAttacks : public CTCBase {
#ifdef FABLE_RETAIL_CDRAWABILITYBUTTONS_TEST_CTORS_PASS27
public:
    CTCHeroRangedAttacks(CThing&);
private:
#endif

public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_HERO_RANGED_ATTACKS; }
#ifdef FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
    bool IsInProcessOfFiringRangedWeapon() const { return FireCycleInProgress; }
#endif
    float GetPullBackAmount() const;                            // 0x00789A70
    float GetShotAccuracyFraction() const;                      // 0x00789A80
#ifdef FABLE_RETAIL_CTCHERORANGEDATTACKS_PROJECTILEMODE
    // Nested opt-in (chunk 1012, row 0x0062BEF0 CWorld::EAUseProjectileWeapon): Ego_r.pdb ?IsToUseFirstPersonTargetingMode@CTCHeroRangedAttacks@@QBE_NXZ
    // (Ego_r 0x00790AB0, after GetShotAccuracyFraction 0x00790A70 / IsAtMaxPullBack 0x00790A90 = retail 0x00789A80 / 0x00789A90) and
    // ?IncrementProjectileWeaponMode@CTCHeroRangedAttacks@@QAEXXZ (Ego_r 0x00790C80, after the ctor 0x00790BB0 = retail 0x00789BB0),
    // out of line in retail at 0x00789AB0 / 0x00789C90. Declarations only.
    bool IsToUseFirstPersonTargetingMode() const;               // 0x00789AB0
    void IncrementProjectileWeaponMode();                       // 0x00789C90
#endif
private:
    CThingCreatureBase*               PParentCreature;          // +0x0c
    CDefPointer<const CHeroCombatDef> PHeroCombatDef;           // +0x10
    bool  FireCycleInProgress;                                  // +0x14
    bool  Aiming;                                               // +0x15
    bool  FireQueued;                                           // +0x16
    bool  Loading;                                              // +0x17
    long  AimingTimer;                                          // +0x18
    long  PullBackTimer;                                        // +0x1c
    float PullBackAmount;                                       // +0x20
    float Accuracy;                                             // +0x24
    float DamageMultiplier;                                     // +0x28
    bool  Decapitate;                                           // +0x2c
    long  ButtonReleaseCancelTimer;                             // +0x30
    float ButtonPressure;                                       // +0x34
    float LastButtonPressure;                                   // +0x38
    float ProjectileWeaponZLockPressure;                        // +0x3c
    float ProjectileWeaponZoomParameter;                        // +0x40
    long  ProjectileWeaponFirstPersonZoomModeIndex;             // +0x44
    unsigned long BowDrawbackSoundID;                           // +0x48
public:
    static void CheckRetailLayout() {
        FABLE_STATIC_ASSERT_AT(122, offsetof(CTCHeroRangedAttacks, PullBackAmount) == 0x20);
        FABLE_STATIC_ASSERT_AT(123, offsetof(CTCHeroRangedAttacks, BowDrawbackSoundID) == 0x48);
    }
};
FABLE_STATIC_ASSERT_AT(126, sizeof(CTCHeroRangedAttacks) == 0x4c);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCHeroRangedAttacks = 0x4c.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CDefPointeeBase;
class CThingCreatureBase;

#pragma pack(push, 1)
class CTCHeroRangedAttacks {
public:
    void*               __vftable;                           // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char       _pad_0x04[0x4];                      // +0x04
    unsigned char       _pad_0x08[0x4];                      // +0x08
    CThingCreatureBase* PParentCreature;                     // +0x0c
    CDefPointeeBase*    PHeroCombatDef_Object;               // +0x10 CDefPointer<CHeroCombatDef_const_>::Object
    bool                FireCycleInProgress;                 // +0x14
    bool                Aiming;                              // +0x15
    bool                FireQueued;                          // +0x16
    bool                Loading;                             // +0x17
    long                AimingTimer;                         // +0x18
    long                PullBackTimer;                       // +0x1c
    float               PullBackAmount;                      // +0x20
    float               Accuracy;                            // +0x24
    float               DamageMultiplier;                    // +0x28
    bool                Decapitate;                          // +0x2c
    unsigned char       _pad_0x2d[0x3];                      // +0x2d
    long                ButtonReleaseCancelTimer;            // +0x30
    float               ButtonPressure;                      // +0x34
    float               LastButtonPressure;                  // +0x38
    float               ProjectileWeaponZLockPressure;       // +0x3c
    float               ProjectileWeaponZoomParameter;       // +0x40
    long                ProjectileWeaponFirstPersonZoomModeIndex; // +0x44
    unsigned long       BowDrawbackSoundID;                  // +0x48
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(168, sizeof(CTCHeroRangedAttacks) == 0x4c);
FABLE_STATIC_ASSERT_AT(169, offsetof(CTCHeroRangedAttacks, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(170, offsetof(CTCHeroRangedAttacks, PParentCreature) == 0xc);
FABLE_STATIC_ASSERT_AT(171, offsetof(CTCHeroRangedAttacks, PHeroCombatDef_Object) == 0x10);
FABLE_STATIC_ASSERT_AT(172, offsetof(CTCHeroRangedAttacks, FireCycleInProgress) == 0x14);
FABLE_STATIC_ASSERT_AT(173, offsetof(CTCHeroRangedAttacks, Aiming) == 0x15);
FABLE_STATIC_ASSERT_AT(174, offsetof(CTCHeroRangedAttacks, FireQueued) == 0x16);
FABLE_STATIC_ASSERT_AT(175, offsetof(CTCHeroRangedAttacks, Loading) == 0x17);
FABLE_STATIC_ASSERT_AT(176, offsetof(CTCHeroRangedAttacks, AimingTimer) == 0x18);
FABLE_STATIC_ASSERT_AT(177, offsetof(CTCHeroRangedAttacks, PullBackTimer) == 0x1c);
FABLE_STATIC_ASSERT_AT(178, offsetof(CTCHeroRangedAttacks, PullBackAmount) == 0x20);
FABLE_STATIC_ASSERT_AT(179, offsetof(CTCHeroRangedAttacks, Accuracy) == 0x24);
FABLE_STATIC_ASSERT_AT(180, offsetof(CTCHeroRangedAttacks, DamageMultiplier) == 0x28);
FABLE_STATIC_ASSERT_AT(181, offsetof(CTCHeroRangedAttacks, Decapitate) == 0x2c);
FABLE_STATIC_ASSERT_AT(182, offsetof(CTCHeroRangedAttacks, ButtonReleaseCancelTimer) == 0x30);
FABLE_STATIC_ASSERT_AT(183, offsetof(CTCHeroRangedAttacks, ButtonPressure) == 0x34);
FABLE_STATIC_ASSERT_AT(184, offsetof(CTCHeroRangedAttacks, LastButtonPressure) == 0x38);
FABLE_STATIC_ASSERT_AT(185, offsetof(CTCHeroRangedAttacks, ProjectileWeaponZLockPressure) == 0x3c);
FABLE_STATIC_ASSERT_AT(186, offsetof(CTCHeroRangedAttacks, ProjectileWeaponZoomParameter) == 0x40);
FABLE_STATIC_ASSERT_AT(187, offsetof(CTCHeroRangedAttacks, ProjectileWeaponFirstPersonZoomModeIndex) == 0x44);
FABLE_STATIC_ASSERT_AT(188, offsetof(CTCHeroRangedAttacks, BowDrawbackSoundID) == 0x48);

#endif // FABLE_RETAIL_CTCHERORANGEDATTACKS
#endif
#endif // FABLE_ENGINE_CTCHERORANGEDATTACKS_H
