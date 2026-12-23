// CTCHeroRangedAttacks::CTCHeroRangedAttacks(CThing* thing) -- CTCBase(thing), own vtable, null combat def, no fire cycle, timers -1, accuracy 100, damage multiplier 1, button pressures 0.01, Z-lock pressure -1, zoom mode -1
// Leaf: ??0CTCHeroRangedAttacks@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCHeroRangedAttacks@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00789BB0, length 101 bytes (`ret 4`). Catalog label "CTCOpinionSource::CTCOpinionSource"
// is propagated: the vtable store 0x0126BAF4 is RTTI .?AVCTCHeroRangedAttacks@@ (CTCBase, CBaseClassNonCopyable, CBaseClass); the
// only caller is the component factory @ 0x004D4A25.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800 (catalog "CEngineSubPrimitive2DClockSprite" is propagated).
// Layout = PDB CTCHeroRangedAttacks (0x4C): PParentCreature +0x0C (not initialised here), PHeroCombatDef +0x10, FireCycleInProgress/
// Aiming/FireQueued/Loading +0x14..+0x17, AimingTimer +0x18, PullBackTimer +0x1C, PullBackAmount +0x20, Accuracy +0x24,
// DamageMultiplier +0x28, Decapitate +0x2C, ButtonReleaseCancelTimer +0x30, ButtonPressure +0x34, LastButtonPressure +0x38,
// ProjectileWeaponZLockPressure +0x3C, ProjectileWeaponZoomParameter +0x40, ProjectileWeaponFirstPersonZoomModeIndex +0x44,
// BowDrawbackSoundID +0x48.
// Shape: init list in declaration order; VC groups the stores by register (zeros in eax, -1 in ecx, 0.01f in edx, other floats
// as immediates).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CCharString; enum ETCInterfaceType;
class CThing;
class CThingCreatureBase;
class CHeroCombatDef;
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
class CTCHeroRangedAttacks : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
 public:             // vtable 0x0126BAF4
    CThingCreatureBase* PParentCreature;            // +0x0c
    CDefPointer<const CHeroCombatDef> PHeroCombatDef;   // +0x10
    bool  FireCycleInProgress;                      // +0x14
    bool  Aiming;                                   // +0x15
    bool  FireQueued;                               // +0x16
    bool  Loading;                                  // +0x17
    long  AimingTimer;                              // +0x18
    long  PullBackTimer;                            // +0x1c
    float PullBackAmount;                           // +0x20
    float Accuracy;                                 // +0x24
    float DamageMultiplier;                         // +0x28
    bool  Decapitate;                               // +0x2c
    long  ButtonReleaseCancelTimer;                 // +0x30
    float ButtonPressure;                           // +0x34
    float LastButtonPressure;                       // +0x38
    float ProjectileWeaponZLockPressure;            // +0x3c
    float ProjectileWeaponZoomParameter;            // +0x40
    long  ProjectileWeaponFirstPersonZoomModeIndex; // +0x44
    unsigned long BowDrawbackSoundID;               // +0x48
    CTCHeroRangedAttacks(CThing& thing);
    public: virtual ~CTCHeroRangedAttacks();   // its own function in retail
};

CTCHeroRangedAttacks::CTCHeroRangedAttacks(CThing& thing)
    : CTCBase(thing)
    , FireCycleInProgress(false)
    , Aiming(false)
    , FireQueued(false)
    , Loading(false)
    , AimingTimer(-1)
    , PullBackTimer(-1)
    , PullBackAmount(0.0f)
    , Accuracy(100.0f)
    , DamageMultiplier(1.0f)
    , Decapitate(false)
    , ButtonReleaseCancelTimer(0)
    , ButtonPressure(0.01f)
    , LastButtonPressure(0.01f)
    , ProjectileWeaponZLockPressure(-1.0f)
    , ProjectileWeaponZoomParameter(0.0f)
    , ProjectileWeaponFirstPersonZoomModeIndex(-1)
    , BowDrawbackSoundID(0)
{
}