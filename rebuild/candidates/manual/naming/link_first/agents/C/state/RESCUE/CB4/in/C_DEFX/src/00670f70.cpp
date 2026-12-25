// CThingCreatureDef::CThingCreatureDef() -- default-construct the creature definition: CThingBaseDef part, zero every speed/stun/combat tuning value, the navigator-type vector, both graphics and the def indices, then the default flag bits (only IsPushedByExplosions set)
// Leaf: ??0CThingCreatureDef
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00670F70, length 331 bytes.
// Callees: CThingBaseDef::CThingBaseDef @ 0x006772D0. Vtable 0x0125B2DC (CThingCreatureDef, RTTI).
// Layout: Ego_r.pdb CThingCreatureDef (0x154) minus 4 up to the STLport vector (retail def base 4 bytes smaller, the
//   CThingBuildingDef rule) and minus 8 after it (PDB vector 16 bytes, retail 12): StunTimeMin +0x70 .. CreatureType
//   +0xc4, NavigatorTypes +0xc8, InitialWeaponDef +0xd4 .. StunnedParticle +0xfc, Graphic +0x100 and EyeGraphic +0x10e
//   (14-byte CEngineGraphic, pack(2)), DefaultOwner +0x11c .. DeadBodyDecayEffect +0x144, flag bytes +0x148/+0x149.
//   No generated engine header exists for the class.
// Shape: every member is zeroed in the mem-initialiser list; the vptr store sinks across the plain zero stores and
//   stops in front of the vector's inline ctor (VC7.1 never sinks an immediate across a member ctor). Members the
//   retail ctor leaves alone (InitialSheathedWeapon, ResetCombatType..., HeroCombat(PC)Def, DeferHits..., LeaderType's
//   neighbours) are simply not initialised. UnsheatheWeaponsAutomatically (bit 5) keeps its value: `and 20h`.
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
