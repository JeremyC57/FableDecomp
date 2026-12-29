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
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
// Opt-in (kit C_SHOTTAB_1): the shot definitions as whole classes, with every virtual function of their class tables (44 slots), the constructors and the members.
// Order, access and signatures: the class records of Ego_r.pdb and FableWin.pdb. The derived classes stand in the other NThingShot_CTCShotDefinition*.h.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#define FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CThing.h"   // the inline getters below cast to CThing
#endif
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
namespace NThingShot {
class CTCShotDefinitionBase : public CTCBase {
#if defined(FABLE_RETAIL_SHOT_BASE_CTOR_PASS33) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
public:
    virtual void OnRemove();
    virtual ETCInterfaceType GetInterfaceType() const;
#endif
#if defined(FABLE_RETAIL_MULTISHOT_LIFETIMES_PASS23) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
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
#if defined(FABLE_RETAIL_PREDICTIVE_SUBSHOT_PASS26) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    CThing* GetPShooter() const { return PShooter.Get(); }
#endif
#if defined(FABLE_RETAIL_SHOT_UPDATEMOVEMENT_PASS26) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    // Original donor call graph0270d6c7/027096fc; access through named const pointer getter.
    const CThing* GetPTargetThing()const{return PTargetThing.Get();}
#endif
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
    void SetMultiArrowShotType(bool multi_arrow) { MultiArrowShotType = multi_arrow; }   // both PDBs; expanded in 0x007BBC65
    bool IsToDie() const;                                               // 0x007BED10
    CThing* GetPBestCollisionThing() const { return PBestCollisionThing.Get(); }                        // both PDBs; expanded in 0x007BDAC7
    void SetBestCollisionType(ECollideType type) { BestCollisionType = type; }                          // both PDBs; expanded in 0x007BDAC7
#endif
#ifdef FABLE_RETAIL_SHOT_ONHIT_PASS29
    bool IsMultiArrowShotType() const { return MultiArrowShotType; }
#endif
    CThing* GetPWeapon() const;                                         // 0x007BEFF0
#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_UPDATE) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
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
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ONHITBYMELEE
    // Retail opt-in (chunk 794, row 0x007039A0 CThingObject::OnHit): the first two virtuals CTCShotDefinitionBase adds after CTCBase's 28
    // slots (vtable 0x0126E1A4 family; CTCShotDefinitionThrow 0x0123CDC4 slot 28 = 0x007BF510, slot 29 = 0x007C22F0), Ego_r.pdb
    // ?OnCollision@CTCShotDefinitionBase@NThingShot@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (slot 28) and
    // ?OnHitByMelee@CTCShotDefinitionBase@NThingShot@@UAEXAAVCThing@@PAV3@ABVC3DVector@@2_N3@Z (slot 29; OnHit calls `[eax+74h]`).
    // Declarations only: no layout change.
    virtual void OnCollision(ECollideType type, const C3DVector& position, const C3DVector& normal, CThing* thing);   // slot 28
    virtual void OnHitByMelee(CThing& hitter, CThing* weapon, const C3DVector& position, const C3DVector& direction, bool knockDown, bool blockable);   // slot 29
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
public:
    virtual bool GetStatToModifyOnHit(EHeroExperienceStatCategory& category); // slot30
    virtual float GetShotDamage() const; // slot31
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
public:virtual long GetWeaponTrailGraphic()const;
protected:
 virtual void InitMovement();virtual void InitAttachedEffects();virtual void UpdateMovement();virtual void UpdateFacingDirection();
 virtual void UpdateCollision(bool&);virtual void UpdateEffects();virtual void UpdateCreatureAwarenessOfMe();virtual void OnSubShotTrigger();virtual void OnPassingTarget();
 virtual bool IsNegatedHit()const;virtual bool IsCreateParticleEffectOnHit()const;
 void OnCollisionProper(bool& killed_me);
#ifdef FABLE_RETAIL_SHOT_DEFINITION_CLASSES
 bool HasPassedTarget() const;   // 0x007BF3D0
 float GetInitialVelocity() const;   // 0x007BEFB0
#endif
#else
protected:
    virtual void UpdateFacingDirection(); // slot32
    virtual void InitMovement(); // slot33
#endif
    C3DVector GetShootAtPos() const; // 007bedd0, Ego_r protected const IBE
#endif
#if (defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SHOTACCESSORS) && defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT)) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    // Retail opt-in (chunk Q20, rows 0x007BCF7F MultiArrow / 0x007BD845 DrainLife InitMovement): the protected inline accessors
    // Ego_r.pdb / FableWin.pdb ?GetShotAccuracyPercentage@CTCShotDefinitionBase@NThingShot@@IBEJXZ (the float AccuracyPercentage +0x40
    // truncated to long: `fld [ebx+40h] ; call _ftol`, 0x007BCFDF) and ?GetShotDef@CTCShotDefinitionBase@NThingShot@@IBEABVCThingShotDef@@XZ
    // (the def behind PShotDef +0x38: `mov ecx,[ebx+38h]`, 0x007BD0B4); no out-of-line copy in Fable.exe. Body only: no layout change.
protected:
    long GetShotAccuracyPercentage() const { return (long)AccuracyPercentage; }
    const CThingShotDef& GetShotDef() const { return *PShotDef; }
#endif
#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_GETINITIALVELOCITY) && !defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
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
#ifdef FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
protected:
    virtual void OnPassingTarget();  // slot 41, 0x004D5483
protected:
    virtual bool IsNegatedHit() const;  // slot 42, 0x004D5484
protected:
    virtual bool IsCreateParticleEffectOnHit() const;  // slot 43, 0x004D5487
public:
#endif
#ifdef FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
// agentFAM05 (2026-11-11): retail virtual(s) this declaration lacks, declaration only (no layout change; the vtable exists). Slots from the TLC
// vtable (agentFAM03 proof, re-verified by agentFAM05); spellings from the Ego_r / FableWin name sets.
public:
    virtual void OnKill();  // slot 14, 0x007BED00
public:
#endif // FABLE_RETAIL_NTHINGSHOT_CTCSHOTDEFINITIONBASE_VSLOTS3
#if defined(FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SELFROWS_P3_A1_1) || defined(FABLE_RETAIL_SHOT_DEFINITION_CLASSES)
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x007BED90: ?SetDieInSeconds@CTCShotDefinitionBase@NThingShot@@IAEXM@Z
protected:
    void SetDieInSeconds(float seconds);
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISTODIE
public:
    bool IsToDie() const;   // 0x007BED10
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_KNOCKDOWN_DECLS
    // Opt-in (rows 0x007BED70 0x007BED80): declarations only; no layout change.
public:
    bool IsKnockDown() const;    // 0x007BED70
    bool IsDecapitate() const;   // 0x007BED80
#endif
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_SETKNOCKDOWN
    // Opt-in (kit C_GETSUBDEF_3, row 0x008C89D0): ?SetKnockDown@CTCShotDefinitionBase@NThingShot@@QAEX_N@Z in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
    // It writes KnockDown +0x66. Declaration only; no layout change.
public:
    void SetKnockDown(bool knock_down);   // 0x007BED30
#endif
};
#ifdef FABLE_RETAIL_CTCSHOTDEFINITIONBASE_MOVEMENT
FABLE_STATIC_ASSERT_AT(158, sizeof(CTCShotDefinitionBase)==0x9c);
#endif
}
#endif
