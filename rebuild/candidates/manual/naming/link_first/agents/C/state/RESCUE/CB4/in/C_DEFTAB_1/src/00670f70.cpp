// CThingCreatureDef::CThingCreatureDef() -- default-construct the creature definition: CThingBaseDef part, zero every speed/stun/combat tuning value, the navigator-type vector, both graphics and the def indices, then the default flag bits (only IsPushedByExplosions set)
// Leaf: ??0CThingCreatureDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00670F70, 331 bytes.
// Name: Ego_r.pdb 0x006A2E40, FableWin.pdb 0x01FB3AF0. It stores the class table 0x0125B2DC (RTTI name CThingCreatureDef).
// Class: engine/CThingCreatureDef.h with the members and the virtual functions of the PDB class record, so the table this unit writes has all 25 slots of Fable.exe.
// Shape: every member is zeroed in the initialiser list. InitialSheathedWeapon, ResetCombatTypeOnUnsheatheDefaultWeapons, HeroCombatDef, HeroCombatPCDef, DeferHitsIfBehindHitter,
//   RecoverEvadeHitsPercent and DeadBodyDecayEffect stay unset, and UnsheatheWeaponsAutomatically keeps its value (`and 20h`), as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#define FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CTHINGBASEDEF_DTOR_DECL
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_CTHINGCREATUREDEF_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREDEF_DTOR_DECL
#define FABLE_RETAIL_CTHINGCREATUREDEF_RTTI_DECLS
#define FABLE_RETAIL_CTHINGCREATUREDEF_VALIDATE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureDef.h"

CThingCreatureDef::CThingCreatureDef()
    : StunTimeMin(0), StunTimeMax(0), StunHealthThreshold(0), DazedTimeMin(0), DazedTimeMax(0),
      DazedHealthThreshold(0), NumSecondsToPersistOnDeath(0), MaxSlowWalkingSpeed(0), MaxWalkingSpeed(0),
      MaxJoggingSpeed(0), MaxRunningSpeed(0), MaxPushingSpeed(0), MaxFlyingSpeed(0), MaxHoverSpeedSlow(0),
      MaxHoverSpeedMedium(0), MaxHoverSpeedFast(0), SpeedRandomisationFactor(0), MaxAcceleration(0),
      HearingRadius(0), FOV(0), Sex((ESex)0), CreatureType((ECreatureType)0),
      InitialWeaponDef(0), PrimaryMeleeWeaponDef(0), SecondaryMeleeWeaponDef(0), RangedWeaponDef(0),
      BrainDef(0), CreatureInteractionType((ECreatureInteractionType)0), Property((EThingCreatureProperty)0), Damage(0), DamageEffectDef(0), StunnedParticle(0),
      DefaultOwner(0), ControlledMovementType((EControlledMovementType)0), CombatTypeDef(0), CombatDiameter(0), LeaderTypeDef(0)
{
    LeaveDeadCreature = false;
    AbleToStrafe = false;
    CreateDummyOnDeath = false;
    ImmuneToAttack = false;
    UseMeleeWeaponAsDefault = false;
    IsWillable = false;
    IsIndestructible = false;
    IsInvulnerableDuringGenericResponse = false;
    IsPushedByExplosions = true;
}
