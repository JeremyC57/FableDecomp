// CCreatureAction_HeroLoadRangedWeapon::CCreatureAction_HeroLoadRangedWeapon(CThingCreatureBase& creature, CThing& ranged_weapon) -- the base action for the hero: speed -1, end time 1.0f, the hero's random "PROJECTILE_WEAPON_LOAD" animation, an empty sound pair, 0 / 0; then PRangedWeapon = the weapon and PAmmo = null
// Leaf: ??0CCreatureAction_HeroLoadRangedWeapon@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0078AE30, 166 bytes, thiscall, `ret 8`. Vtable 0x0126B9D4.
// Identity (proven): it stores vtable 0x0126B9D4 whose RTTI is .?AVCCreatureAction_HeroLoadRangedWeapon@@; Ego_r.pdb
//   ??0CCreatureAction_HeroLoadRangedWeapon@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z (donor 0x00791DF0); the PDB members are
//   PRangedWeapon (CIntelligentPointer<CThing>, +0xa8, vtable 0x01238C6C) and PAmmo (CIntelligentPointer<CThingObject>, +0xb0,
//   vtable 0x0125A858); the literal 0x012657BC is "PROJECTILE_WEAPON_LOAD".
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCreatureActionBase::GetRandomAnimFromName(const
//   CThingCreatureBase&, const CCharString&) 0x006924B0 (`__fastcall`), CCreatureActionBase::CCreatureActionBase(
//   CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::~CCharString() 0x0099EAE0, CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10,
//   CBaseIntelligentPointer::SetPItem(CBaseObject*) 0x00A01B90.
// Shape: the landed BanditKingChangeWeapons constructor (0x008C7F60) with end time 1.0f, then two inline
//   CIntelligentPointer<T>(T*) member constructors (base ctor, own vtable, SetPItem).
// Layout: engine/CCreatureAction_HeroLoadRangedWeapon.h (retail sizeof 0xb8, PRangedWeapon +0xa8, PAmmo +0xb0).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CLASS
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREACTION_HEROLOADRANGEDWEAPON_CONSTRUCTORS
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CThingObject.h"
#include "engine/CCreatureAction_HeroLoadRangedWeapon.h"
CCreatureAction_HeroLoadRangedWeapon::CCreatureAction_HeroLoadRangedWeapon(CThingCreatureBase& creature, CThing& ranged_weapon)
    : CCreatureActionBase(creature, -1.0f, 1.0f, GetRandomAnimFromName(creature, "PROJECTILE_WEAPON_LOAD"), CSoundPair(), 0, 0)
    , PRangedWeapon(&ranged_weapon)
    , PAmmo(0)
{
}
