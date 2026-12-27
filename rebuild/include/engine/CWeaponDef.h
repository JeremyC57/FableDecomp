#ifndef FABLE_ENGINE_CWEAPONDEF_H
#define FABLE_ENGINE_CWEAPONDEF_H
// CWeaponDef (new retail-model header, agentSCR 2026-11-10; the generated flattened Ego_r copy stays in engine/_quarantine/).
// RTTI .?AVCWeaponDef@@ : CSubDefClassBase : CDefClassBase : CDefPointeeBase : CResource : CIVCountedPointeeBase
// (ghidra_out/rtti_bases.tsv). Members: Ego_r.pdb CWeaponDef (struct_layouts_egor.tsv, 0xF4 there) in order and spelling at the
// retail offsets: Ego_r's two CArray<CDefString> in CObjectAugmentationParticleSet and its two maps are 4 bytes larger each
// (Dinkumware), so Shot (Ego_r +0xAC) is retail +0xA0 and sizeof is 0xE4 (as engine/_quarantine/CWeaponDef.h computes).
// Retail evidence: Class +0x2C is the argument of CTCWeapon::IsMeleeWeaponClass in 0x005C8459 / 0x005C9A95 (`mov ecx,[eax+2Ch]`),
// Shot +0xA0 the def index the screens and 0x005C3180 GetActiveProjectileWeaponDamage pass to GetPDefFromGlobalIndex (a
// CThingShotDef, whose HitThingDamage +0x54 they read). StatGetTypeName: the inline class-name literal the landed
// GetSubDef<CWeaponDef> 0x0042B1A6 builds ('CWeaponDef', Ego_r ?StatGetTypeName@CWeaponDef@@SI?AVCCharString@@XZ).
// Composite members are opaque byte arrays (their real types in the comments). Requires FABLE_RETAIL_DEF_CLASS_BASE.
#ifndef FABLE_RETAIL_DEF_CLASS_BASE
#error engine/CWeaponDef.h is the retail def model: define FABLE_RETAIL_DEF_CLASS_BASE before including it
#else
#include <stddef.h>
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/EWeaponClass.h"
class CPersistContext;
#ifdef FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/EObjectAugmentationType.h"
// CWeaponTrailGraphicSet: Ego_r.pdb (struct_layouts_egor.tsv, 8 bytes: long Attack +0, long Knockdown +4); no shared header of its
// own, declared with the opt-in that needs it.
#ifdef FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS
// NF58 opt-in (round 7, row 0x004E9299 _Rb_tree<EObjectAugmentationType, pair<.., CWeaponTrailGraphicSet> >::_M_insert): both PDB name
// sets spell the type as a class (`VCWeaponTrailGraphicSet@@`, 617 symbols, never `U`), and the landed GFSerialiseMapBinaryIn caller
// 0x004E9156 binds that spelling; same layout, members public.
class CWeaponTrailGraphicSet {
public:
#ifdef FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CTOR
    // NF61 opt-in (round 7, row 0x004E9156 GFSerialiseMapBinaryIn<CWeaponTrailGraphicSet, EObjectAugmentationType, ..>): Ego_r.pdb
    // ??0CWeaponTrailGraphicSet@@QAE@XZ, inline in retail: both indices -1 (the value-initialised pair<K, V> of that loop stores
    // `or dword ptr [ebp-1Ch],0FFFFFFFFh ; or dword ptr [ebp-18h],0FFFFFFFFh`, 0x004E91D4 / 0x004E91D8).
    CWeaponTrailGraphicSet() : Attack(-1), Knockdown(-1) {}
#endif
    long Attack;
    long Knockdown;
};
#else
struct CWeaponTrailGraphicSet {
    long Attack;
    long Knockdown;
};
#endif
#endif
class CWeaponDef : public CSubDefClassBase {
public:
    static CCharString __fastcall StatGetTypeName() { return CCharString("CWeaponDef", -1); }   // inline (Ego_r name set)
#ifdef FABLE_RETAIL_CWEAPONDEF_TOOHEAVY
    // agentFAM09 opt-in (row 0x0121F610, its dynamic initializer): Ego_r.pdb / FableWin.pdb `dynamic initializer for
    // 'CWeaponDef::TooHeavyAnimationGroupName'' ("TOO_HEAVY" at 0x013BAF5C), public static const per Anniv360 Test PDB (third
    // source) ?TooHeavyAnimationGroupName@CWeaponDef@@2VCCharString@@B. Static member: no layout change.
    static const CCharString TooHeavyAnimationGroupName;                 // 0x013BAF5C
#endif
    virtual void Transfer(CPersistContext&);                         // ?Transfer@CWeaponDef@@UAEXAAVCPersistContext@@@Z
    virtual void Copy(const CDefClassBase*);                         // ?Copy@CWeaponDef@@UAEXPBVCDefClassBase@@@Z
    virtual unsigned long GetSizeofClass();                          // ?GetSizeofClass@CWeaponDef@@UAEKXZ
    unsigned char _pad_0x25[0x3];                                    // +0x25
    long          Type;                                              // +0x28 EWeaponType
    EWeaponClass  Class;                                             // +0x2c
    unsigned long Property;                                          // +0x30
    CCharString   AnimationGroupName;                                // +0x34
    long          SheatheObject;                                     // +0x38
    bool          SheatheObjectAlwaysVisible;                        // +0x3c
    float         AnimationSpeedVal;                                 // +0x40
    float         Damage;                                            // +0x44
    long          DamageType;                                        // +0x48 EDamageAttribute
    long          Explosion;                                         // +0x4c
#ifdef FABLE_RETAIL_CWEAPONDEF_FLOURISHPARTICLES
    // agentC29 (row 0x00735FD0): Ego_r CObjectAugmentationParticleSet FlourishParticles (44 bytes here: PeriodSecs +0x50, ParticleEffect +0x54,
    // ParticleEffectToBlendTo +0x58, StartPoint +0x64, EndPoint +0x70 as retail reads them). Needs engine/CObjectAugmentationParticleSet.h.
    CObjectAugmentationParticleSet FlourishParticles;                // +0x50
#else
    unsigned char FlourishParticles[0x2c];                           // +0x50 CObjectAugmentationParticleSet
#endif
#ifdef FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
    // Opt-in (wf20, row 0x00839100): the member's real Ego_r type (struct_layouts_egor.tsv CWeaponDef FlourishSpecialWeaponTrail).
    CWeaponTrailGraphicSet FlourishSpecialWeaponTrail;               // +0x7c
#else
    long          FlourishSpecialWeaponTrail[2];                     // +0x7c CWeaponTrailGraphicSet {Attack, Knockdown}
#endif
#ifdef FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
    // Opt-in (wf20, row 0x00839100 CThingGameObject::GetWeaponTrailGraphicIndex): the member's real type (struct_layouts_egor.tsv
    // CWeaponDef WeaponTrails, std::map<EObjectAugmentationType,CWeaponTrailGraphicSet,std::less<..>,std::allocator<..> >), the
    // three-word STLport tree of stlport/fable_map.h (retail +0x84..+0x90; header node +0, node key +0x10, value +0x14).
    std::map<EObjectAugmentationType,CWeaponTrailGraphicSet> WeaponTrails; // +0x84
#else
    unsigned char WeaponTrails[0xc];                                 // +0x84 map<EObjectAugmentationType,CWeaponTrailGraphicSet>
#endif
    bool          UseAnalogueLoading;                                // +0x90
    long          MissileLoadCarrySlot;                              // +0x94
    CCharString   ProjectileWeaponHelperNameTip;                     // +0x98
    CCharString   ProjectileWeaponHelperNameBase;                    // +0x9c
    long          Shot;                                              // +0xa0 (def index of the CThingShotDef the weapon fires)
    long          Ammo;                                              // +0xa4
    long          TargetingRange;                                    // +0xa8
    float         TargetingFOV;                                      // +0xac
#ifdef FABLE_RETAIL_WEAPON_ARROW_TRAIL_PASS26
    std::map<EObjectAugmentationType,long> ArrowTrails;
#else
    unsigned char ArrowTrails[0xc];                                  // +0xb0 map<EObjectAugmentationType,long>
#endif
#ifdef FABLE_RETAIL_CWEAPONDEF_RELOADSPEEDRANGE
    // Opt-in (row 0x004E2612): the member with its original type (Ego_r.pdb); engine/CFloatRange.h stands before this header. No layout change.
    CFloatRange   ReloadSpeedRange;                                  // +0xbc
#else
    float         ReloadSpeedRange[2];                               // +0xbc CFloatRange {HighValue, LowValue}
#endif
    bool          ProjectileWeaponAutoReload;                        // +0xc4
    bool          ProjectileWeaponStartLoaded;                       // +0xc5
    bool          UseExtendedProjectileTrails;                       // +0xc6
    long          NextWeaponForBoss;                                 // +0xc8
    float         MeleeTargetingArc;                                 // +0xcc
    bool          NeedsLoading;                                      // +0xd0
    CCharString   UnsheatheToCombatAnim;                             // +0xd4
    CCharString   UnsheatheToNormalAnim;                             // +0xd8
    CCharString   SheatheFromCombatAnim;                             // +0xdc
    CCharString   SheatheFromNormalAnim;                             // +0xe0
#ifdef FABLE_RETAIL_CWEAPONDEF_ALLOC
// Opt-in (agent DEF, 2026-12-06, row 0x004E3D15 CWeaponDef::Alloc): the static allocator ?Alloc@CWeaponDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb).
// Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CWEAPONDEF_CTOR_DECL
    // Opt-in (agent DEF, 2026-12-06, row 0x004E3D15 CWeaponDef::Alloc): declarations only, no layout change.
    // ??0CWeaponDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x004E2612; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
public:
    CWeaponDef();
#endif
};
FABLE_STATIC_ASSERT_AT(92, offsetof(CWeaponDef, Class) == 0x2c);
FABLE_STATIC_ASSERT_AT(93, offsetof(CWeaponDef, Damage) == 0x44);
FABLE_STATIC_ASSERT_AT(94, offsetof(CWeaponDef, Shot) == 0xa0);
#ifdef FABLE_RETAIL_CWEAPONDEF_WEAPONTRAILS
FABLE_STATIC_ASSERT_AT(96, offsetof(CWeaponDef, UseAnalogueLoading) == 0x90);
#endif
FABLE_STATIC_ASSERT_AT(98, sizeof(CWeaponDef) == 0xe4);
#endif // FABLE_RETAIL_DEF_CLASS_BASE
#endif // FABLE_ENGINE_CWEAPONDEF_H
