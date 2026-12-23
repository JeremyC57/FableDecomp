#ifndef FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONBASE_H
#define FABLE_ENGINE_NTHINGSHOT_CTCSHOTDEFINITIONBASE_H
// NThingShot::CTCShotDefinitionBase (new, chunk 770): RTTI .?AVCTCShotDefinitionBase@NThingShot@@ (class key V, pdb_class_keys.tsv),
// vtable 0x0126E1A4; base CTCBase (0xC bytes, engine/CTCBase.h).
// Layout (Ego_r.pdb names; retail offsets: the STLport vector is 12 bytes, so from PTargetThing on every member sits 4 below the PDB;
// the landed GetInitialVelocity 0x007BEFB0 reads PShotDef at +0x38, the row 0x007BEFF0 PWeapon at +0x30):
//   PEffect +0x0C, HitThingsList +0x14, PTargetThing +0x20, PShooter +0x28, PWeapon +0x30, PShotDef +0x38. Only the members up to
//   PWeapon are modelled (no sizeof assertion); virtual overrides are not declared.
// Name set (Ego_r.pdb, donor order CanBeHitByMeleeStrike / GetInitialVelocity / GetPWeapon = retail 0x007BEFA0 / 0x007BEFB0 /
//   0x007BEFF0): ?GetPWeapon@CTCShotDefinitionBase@NThingShot@@QBEPAVCThing@@XZ.
// Includers define FABLE_RETAIL_CTCBASE, FABLE_RETAIL_CTHING and FABLE_RETAIL_CINTELLIGENTPOINTER first.
#include "engine/CTCBase.h"
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#include "engine/CThingShotDef.h"
#include "engine/C3DVector.h"
#include "engine/ECollideType.h"
#include "engine/CDefPointer.h"
#include "engine/EHeroExperienceStatCategory.h"
class CMeleeCombatAbilityDef;
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
namespace NHitLocations{class CHitLocation;}
#else
class CHitLocation;
#endif
#endif
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThing;
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
class C3DVector;
enum ECollideType;                                                      // MS forward enum (chunk 794)
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT_POSITION
class C3DVector;
#endif
#include "engine/CDefPointer.h"
#include "engine/CThingShotDef.h"
class CMeleeCombatAbilityDef;
#endif
class C3DVector; class CThing; enum ECollideType; enum EHeroExperienceStatCategory; enum ETCInterfaceType;
namespace NThingShot {
class CTCShotDefinitionBase : public CTCBase {
#ifndef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_CANBEHITBYMELEESTRIKE   // that row stands on the flattened CTCBase
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
#if !((defined(FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23)))
    virtual ~CTCShotDefinitionBase();
#endif
    virtual void OnRemove();
    virtual void OnKill();
    virtual void OnCollision(ECollideType, const C3DVector &, const C3DVector &, CThing *);
    virtual void OnHitByMelee(CThing &, CThing *, const C3DVector &, const C3DVector &, bool, bool);
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory &);
    virtual float GetShotDamage() const;
    virtual long GetWeaponTrailGraphic() const;
protected:
    virtual void InitMovement();
    virtual void InitAttachedEffects();
    virtual void UpdateMovement();
    virtual void UpdateFacingDirection();
    virtual void UpdateCollision(bool &);
    virtual void UpdateEffects();
    virtual void UpdateCreatureAwarenessOfMe();
    virtual void OnSubShotTrigger();
    virtual void OnPassingTarget();
    virtual bool IsNegatedHit() const;
    virtual bool IsCreateParticleEffectOnHit() const;
#endif

#ifdef FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23
// Both complete original PDB type records; real lifetimes for self-contained fixtures.
public: CTCShotDefinitionBase(CThing&); virtual ~CTCShotDefinitionBase();
#endif
#ifdef FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
public:
static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_SHOT_DEFINITION;}
#endif
#ifdef FABLE_RETAIL_MISSILE_VOLLEY_ACCESSORS_PASS31
public:
    const CDefPointer<const CThingShotDef>& GetPShotDef() const { return PShotDef; }
    void SetCanBeDeflected(bool);
    void SetDecapitate(bool);
#endif
public:
#ifdef FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_SHOT_DEFINITION;}
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISABLETOBEDEFLECTED
    // NF67 opt-in (round 7, row 0x00869020 CHitParameters::SetAsModifiedByArmour): Ego_r.pdb ?IsAbleToBeDeflected@CTCShotDefinitionBase@NThingShot@@QBE_NXZ,
    // out of line in retail at 0x007BED60 (`mov al,[ecx+68h] ; ret` = CanBeDeflected +0x68 below, Ego_r +0x6C; its one caller
    // 0x008691F3 reaches it through the TCI_SHOT_DEFINITION (119 = 0x77) lookup of the hit's weapon: bit 23 of +0x2C, LowerBound 0x004365B0).
    // StatGetInterfaceType as FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT / FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE declare it. Declarations only: no layout change.
#if !defined(FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT) && !defined(FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE)
    static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return TCI_SHOT_DEFINITION;}
#endif
    bool IsAbleToBeDeflected() const;                                   // 0x007BED60
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISBLOCKABLE
    // LF1 opt-in (link-first, row 0x007BEE20): Ego_r.pdb 0x007BDD00 / FableWin.pdb 0x026FBA40 ?IsBlockable@CTCShotDefinitionBase@NThingShot@@QBE_NXZ
    // (`mov eax,[ecx+38h] ; mov al,[eax+91h] ; ret`: the CThingShotDef IsBlockable +0x91 behind PShotDef +0x38). Declaration only: no layout change.
public:
    bool IsBlockable() const;                                           // 0x007BEE20
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_CANBEHITBYMELEESTRIKE
    // LF1 opt-in (link-first, row 0x007BEFA0): Ego_r.pdb 0x007BDE80 / FableWin.pdb 0x02703400
    // ?CanBeHitByMeleeStrike@CTCShotDefinitionBase@NThingShot@@QBE_NXZ (`mov ecx,[ecx+38h] ; mov al,[ecx+81h] ; ret`: the CThingShotDef
    // IsHittableByMelee +0x81 behind PShotDef +0x38); called out of line by 0x00857250. Declaration only: no layout change.
public:
    bool CanBeHitByMeleeStrike() const;                                 // 0x007BEFA0
#endif
#ifdef FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26
    CThing* GetPShooter() const { return PShooter.Get(); }
#endif
#ifdef FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26
    // Original donor call graph0270d6c7/027096fc; access through named const pointer getter.
    const CThing* GetPTargetThing()const{return PTargetThing.Get();}
#endif
#ifdef FABLE_RETAIL_SHOT_ONHIT_PASS29
    bool IsMultiArrowShotType() const { return MultiArrowShotType; }
#endif
    CThing* GetPWeapon() const;                                         // 0x007BEFF0
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_UPDATE
    // NF66 opt-in (row 0x006666A0 CThingCreatureBase::WorldUpdate): Ego_r.pdb ?Update@CTCShotDefinitionBase@NThingShot@@QAEXXZ (public,
    // out of line at 0x007C21A0). Declaration only: no layout change.
    void Update();                                                      // 0x007C21A0
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
    // Retail opt-in (chunk 1025, row 0x007C0AD0 NThingShot::CreateShot): Ego_r.pdb / FableWin.pdb
    // ?Init@CTCShotDefinitionBase@NThingShot@@QAEXV?$CDefPointer@$$CBVCThingShotDef@@@@PAVCThing@@1PBV4@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z
    // (the target-thing overload; both CreateShot overloads call it at 0x007C0690). Declaration only; the three floats are named after
    // the members they fill (AccuracyPercentage, DamageMultiplier, ShotBuildupTime; descriptive).
    void Init(CDefPointer<const CThingShotDef> def, CThing* shooter, CThing* weapon, const CThing* target, float accuracy,
              float damageMultiplier, float buildupTime, const CDefPointer<const CMeleeCombatAbilityDef>& ability);   // 0x007C0690
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ADDTHINGTOAVOID
    // NF74 opt-in (row 0x008F3630 CCreatureAction_DragonRearUpFull::PerformAction): Ego_r.pdb / FableWin.pdb
    // ?AddThingToAvoid@CTCShotDefinitionBase@NThingShot@@QAEXABVCThing@@@Z, out of line in retail at 0x007C0FB0 (66 bytes, `ret 4`: the
    // thing pushed onto HitThingsList through a CIntelligentPointer<const CThing>, Ego_d local `ip`). Declaration only.
    void AddThingToAvoid(const CThing& thing);                           // 0x007C0FB0
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT_POSITION
    // Retail opt-in (wf9, row 0x008C6860 CCreatureAction_TrollThrowProjectile::PerformAction): the target-position overload, Ego_r.pdb
    // (0x007BE730) / FableWin.pdb (0x017D75C1)
    // ?Init@CTCShotDefinitionBase@NThingShot@@QAEXV?$CDefPointer@$$CBVCThingShotDef@@@@PAVCThing@@1ABVC3DVector@@MMMABV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@Z,
    // out of line in retail at 0x007BF790. Declaration only; needs FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT. Parameter names as the overload above.
    void Init(CDefPointer<const CThingShotDef> def, CThing* shooter, CThing* weapon, const C3DVector& target, float accuracy,
              float damageMultiplier, float buildupTime, const CDefPointer<const CMeleeCombatAbilityDef>& ability);   // 0x007BF790
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
public:
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
public:
protected:
 void OnCollisionProper(bool& killed_me);
#else
protected:
#endif
    C3DVector GetShootAtPos() const; // 007bedd0, Ego_r protected const IBE
#endif
#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS) && defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT)
    // Retail opt-in (chunk Q20, rows 0x007BCF7F MultiArrow / 0x007BD845 DrainLife InitMovement): the protected inline accessors
    // Ego_r.pdb / FableWin.pdb ?GetShotAccuracyPercentage@CTCShotDefinitionBase@NThingShot@@IBEJXZ (the float AccuracyPercentage +0x40
    // truncated to long: `fld [ebx+40h] ; call _ftol`, 0x007BCFDF) and ?GetShotDef@CTCShotDefinitionBase@NThingShot@@IBEABVCThingShotDef@@XZ
    // (the def behind PShotDef +0x38: `mov ecx,[ebx+38h]`, 0x007BD0B4); no out-of-line copy in Fable.exe. Body only: no layout change.
protected:
    long GetShotAccuracyPercentage() const { return (long)AccuracyPercentage; }
    const CThingShotDef& GetShotDef() const { return *PShotDef; }
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_GETINITIALVELOCITY
    // Retail opt-in (hand2b, row 0x007BBB3B): Ego_r.pdb ?GetInitialVelocity@CTCShotDefinitionBase@NThingShot@@IBEMXZ (protected const),
    // out of line in retail at 0x007BEFB0 (landed). Declaration only.
protected:
    float GetInitialVelocity() const;                                    // 0x007BEFB0
#endif
protected:
    CIntelligentPointer<CThing> PEffect;                                // +0x0c
    std::vector<CIntelligentPointer<const CThing> > HitThingsList;      // +0x14
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
private:
#endif
    CIntelligentPointer<const CThing> PTargetThing;                     // +0x20
    CIntelligentPointer<CThing> PShooter;                               // +0x28
    CIntelligentPointer<CThing> PWeapon;                                // +0x30
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
    // Retail opt-in (Codex 2026-11-10): full donor tail shifted four bytes after HitThingsList.
    CDefPointer<const CThingShotDef> PShotDef; //38
    CDefPointer<const CMeleeCombatAbilityDef> PShotAbilityDef; //3c
    float AccuracyPercentage; //40
    float DamageMultiplier; //44
    float ShotBuildupTime; //48
    long StartFrame; //4c
    bool SubShotsTriggered; //50
    unsigned char TargetPos[12]; //51, C3DVector; opaque to preserve its odd native offset
    unsigned char _pad5d[3];
    long DieOnFrame; //60
    bool PassedTarget,MadeSound,KnockDown,Decapitate,CanBeDeflected; //64..68
    float InitialVelocity; //6c
    C3DVector BestCollisionPos; //70
    C3DVector BestCollisionNormal; //7c
    CIntelligentPointer<CThing> PBestCollisionThing; //88
    ECollideType BestCollisionType; //90
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
    NHitLocations::CHitLocation* PBestCollisionHitLocation;
#else
    CHitLocation* PBestCollisionHitLocation;
#endif //94
    bool MultiArrowShotType; //98
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SELFROWS_P3_A1_1
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x007BED90: ?SetDieInSeconds@CTCShotDefinitionBase@NThingShot@@IAEXM@Z
protected:
    void SetDieInSeconds(float seconds);
#endif
};
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
FABLE_STATIC_ASSERT_AT(158, sizeof(CTCShotDefinitionBase)==0x9c);
#endif
}
#endif
