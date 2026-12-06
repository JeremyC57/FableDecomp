#ifndef FABLE_ENGINE_CTHINGSHOTDEF_H
#define FABLE_ENGINE_CTHINGSHOTDEF_H
#include "engine/CParentDefClassBase.h"
#ifdef FABLE_RETAIL_DRAGON_FIREBALL_MOVEMENT_PASS30
#include "engine/CFloatRange.h"
#endif
#ifdef FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#include "engine/CDefString.h"
#endif
// Retail opt-in (Codex 2026-11-10): RTTI vtable01234e2c proves CParentDefClassBase;
// the PDB field sequence is four bytes earlier after its STLport vector shrinks.
// Parent size39h aligns the first float Speed at3ch, as GetInitialVelocity007befb0.
class CThingShotDef : public CParentDefClassBase {
public:
    float         Speed;                                     // +0x3c
    long          PrimaryEffect;                             // +0x40
    long          PrimaryEffectSound;                        // +0x44
    long          AttachedContinuousEffect;                  // +0x48
    long          AttachedContinuousSound;                   // +0x4c
    bool          UseEndTimeLineOnContinousEffect;           // +0x50
    unsigned char _pad_0x51[0x3];                            // +0x51
    float         HitThingDamage;                            // +0x54
    float         HitThingShieldDamage;                      // +0x58
    bool          CauseDamage;                               // +0x5c
    unsigned char _pad_0x5d[0x3];                            // +0x5d
#ifdef FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
    // Opt-in (wf9, row 0x008C6860 CCreatureAction_TrollThrowProjectile::PerformAction): the member with its Ego_r.pdb type and name
    // (CDefString ShotDefinitionClassName), so callers reach the class name through CDefString's own inline conversion / GetString.
    // Needs FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_CCHARSTRING. Same offset and size.
    CDefString    ShotDefinitionClassName;                   // +0x60
#else
    long          ShotDefinitionClassName_TablePos;          // +0x60 CDefString::TablePos
#endif
#ifdef FABLE_RETAIL_DRAGON_FIREBALL_MOVEMENT_PASS30
    CFloatRange ShotOffsetAngleRange;
    CFloatRange ShotOffsetRadiusRange;
#else
    float         ShotOffsetAngleRange_HighValue;            // +0x64 CFloatRange::HighValue
    float         ShotOffsetAngleRange_LowValue;             // +0x68 CFloatRange::LowValue
    float         ShotOffsetRadiusRange_HighValue;           // +0x6c CFloatRange::HighValue
    float         ShotOffsetRadiusRange_LowValue;            // +0x70 CFloatRange::LowValue
#endif
    long          ExplosionDef;                              // +0x74
    long          GroundExplosionDef;                        // +0x78
    long          ObjectDef;                                 // +0x7c
    bool          LeavesObjectBehind;                        // +0x80
    bool          IsHittableByMelee;                         // +0x81
    bool          IsDeflectedOnHitByMelee;                   // +0x82
    unsigned char _pad_0x83[0x1];                            // +0x83
    float         MeleeHitDeflectionDamageMultiplier;        // +0x84
    bool          FaceMovementDirection;                     // +0x88
    bool          AllowDeflections;                          // +0x89
    bool          BounceOnGround;                            // +0x8a
    unsigned char _pad_0x8b[0x1];                            // +0x8b
    float         Bounciness;                                // +0x8c
    bool          RotateOnDeflection;                        // +0x90
    bool          IsBlockable;                               // +0x91
    unsigned char _pad_0x92[0x2];                            // +0x92
    unsigned char DamageType[0x4];                           // +0x94 EDamageAttribute
    long          NumSubShots;                               // +0x98
    long          SubShotType;                               // +0x9c
    float         SubShotCreationTime;                       // +0xa0
    float         SubShotMaxAngle;                           // +0xa4
    bool          RemoveMainShotOnSubShotCreation;           // +0xa8
    bool          DoesExplosionDamageCaster;                 // +0xa9
    bool          CanHitRollingTargets;                      // +0xaa
    bool          PreventSlidingOnCollision;                 // +0xab
#ifdef FABLE_RETAIL_CTHINGSHOTDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CThingShotDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
public: static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CTHINGSHOTDEF_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00458D69: ?GetSizeofClass@CThingShotDef@@UAEKXZ (FableWin.pdb)
public:
    virtual unsigned long GetSizeofClass();
#endif
#ifdef FABLE_RETAIL_CTHINGSHOTDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x004627DC CThingShotDef::Alloc): declarations only, no layout change.
    // ??0CThingShotDef@@QAE@XZ (Ego_r.pdb + FableWin.pdb) is the landed out-of-line default constructor 0x00458D3F; Alloc reaches it by a tail `jmp` after operator new.
    // R1: compiler-generated in Ego_r + FableWin
    // Ego_r.pdb and FableWin.pdb type records mark this default ctor compiler-generated (implicit in retail's class); it is declared
    // here, per the tailjmp recipe of the 2026-12-06 Alloc brief, so the factory calls the landed copy (ruling requested, agent DEF NOTES).
    // CDefClassBase pure-virtual overrides that both PDBs' CThingShotDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Transfer@CThingShotDef@@UAEXAAVCPersistContext@@@Z 0x00458D6F (Ego_r.pdb + FableWin.pdb)
    //   ?Copy@CThingShotDef@@UAEXPBVCDefClassBase@@@Z 0x00462678 (Ego_r.pdb + FableWin.pdb)
public:
    CThingShotDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
#endif
};
FABLE_STATIC_ASSERT_AT(61, sizeof(CThingShotDef)==0xac);
#endif
