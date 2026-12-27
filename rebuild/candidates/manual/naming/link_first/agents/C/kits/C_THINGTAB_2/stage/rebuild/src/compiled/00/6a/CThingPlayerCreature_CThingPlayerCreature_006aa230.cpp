// CThingPlayerCreature::~CThingPlayerCreature() -- player creature dtor: if it is in melee, deregister it from the combat manager as a destroyed combatant; then the member dtors (movement def and hero combat def pointers, the relative movement acceleration map) and ~CThingCreatureBase
// Leaf: ??1CThingPlayerCreature@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AA230, 161 bytes, tail jump to the base destructor.
// Identity: the vtable store 0x012457FC carries RTTI `.?AVCThingPlayerCreature@@` (rtti_bases: CThingPlayerCreature :
//   CThingCreatureBase); Ego_r.pdb has `??1CThingPlayerCreature@@UAE@XZ`. The catalog label is right.
// Callees: CThingCreatureBase::IsInMelee 0x00661E80 (Ego_r `?IsInMelee@CThingCreatureBase@@QBE_NXZ`, bound so: the body returns
//   MeleeAttacker || MeleeAttacked, bits 2/3 of +0x15C), CThingCreatureBase::GetCombatManager 0x00661ED0 (Ego_r
//   `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ`: the non-const overload, its body goes through the non-const
//   world getter 0x004C7AA0 where the const one at 0x00661EC0 uses 0x004C7AB0; the bound spellings return a pointer),
//   CCombatManager::DeregisterDestroyedCombatant 0x006ED9E0 (Ego_r `QAEXAAVCThingCreatureBase@@@Z`), the map's out-of-line
//   std::_Rb_tree<EGameAction, pair<const EGameAction, pair<C3DVector, long> >, ...>::_M_erase 0x00527910 (private; frees each
//   node with free 0x00BFEA14, no element dtors), free 0x00BFEA14 (the map header), CThingCreatureBase::~CThingCreatureBase
//   0x006661B0 (tail jump; its first store is the CThingCreatureBase vtable 0x0125AC0C). Virtual call: each def's slot 1 on the
//   last reference.
// Layout: Ego_r.pdb CThingPlayerCreature (0x230) with retail STLport sizes; the base CThingCreatureBase is 0x160 in retail
//   (engine/CThingPlayerCreature.h over engine/CThingCreatureBase.h; account C, 2026-12-26; before, a local model of the base).
//   RelativeMovementAccelerationComponents +0x1A8 (map 0xC), RelativeMovementAcceleration +0x1B4, ..., PHeroCombatDef +0x1E8,
//   PPlayerMovementDef +0x1EC, ImpulseVelocity +0x1F0, LeanAngle +0x1FC, MovementBandType +0x200.
// Shape: user body `if (IsInMelee()) GetCombatManager().DeregisterDestroyedCombatant(*this);`, then the implicit member dtors in
//   reverse order: the two CDefPointer releases (pointer read once into a local, `dec [ecx+4] ; jne`), the map's ~_Rb_tree
//   (clear: out-of-line _M_erase when node_count != 0) and ~_Rb_tree_base (header free).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#define FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERDESTROYEDCOMBATANT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ACCELERATIONMAP
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONDIE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_PREONKILL
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONHIT_PASS26
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONCOLLISION
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_WORLDUPDATEBULLETTIME
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_OVERRIDES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/EMovementType.h"
enum EGameAction;
#include "engine/CThingPlayerCreature.h"
#include "engine/CCombatManager.h"

CThingPlayerCreature::~CThingPlayerCreature()
{
    if (IsInMelee())
        GetCombatManager().DeregisterDestroyedCombatant(*this);
}