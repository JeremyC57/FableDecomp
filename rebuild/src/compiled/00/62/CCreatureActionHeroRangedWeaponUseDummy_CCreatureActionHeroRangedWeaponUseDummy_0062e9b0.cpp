// ?A0x13af75c9::CCreatureAction_HeroRangedWeaponUseDummy::CCreatureAction_HeroRangedWeaponUseDummy(CThingCreatureBase&) -- base
//   CCombatActionBase(creature, 150, zeroed CSoundPair), then this class's vtable (0x01259BD4)
// Leaf: ??0CCreatureAction_HeroRangedWeaponUseDummy@?A0x
// Names: ??0CCreatureAction_HeroRangedWeaponUseDummy@?A0x13af75c9@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0062E9B0, 53 bytes, `ret 4`. Callee: ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030.
// Names (agent DEF8, 2026-12-06, NAME_FIXES_QUEUE PRIORITY def9): Ego_r.pdb + FableWin.pdb
//   ??0CCreatureAction_HeroRangedWeaponUseDummy@?A0xe59e1aad@@QAE@AAVCThingCreatureBase@@@Z (reference; the body passes the one pointer-sized
//   argument straight to the base constructor's reference parameter). Was ??0CCreatureAction_HeroRangedWeaponUseDummy@@QAE@PAVCThingCreatureBase@@@Z
//   (pointer form, global namespace, row-local CSoundPair / CCombatActionBase models with a `v00` vftable).
// Namespace: TU-local class (anonymous namespace) of the CWorld TU: retail RTTI .?AVCCreatureAction_HeroRangedWeaponUseDummy@?A0x13af75c9@@
//   (the PDBs' own builds carry ?A0xe59e1aad; GOTCHAS 501: the exe's hash is retail's). This row emits its own per-TU hash, so the Leaf line stops
//   at ?A0x (GOTCHAS 527) and the full spelling is written on the Names line with the retail hash (precedent: landed 0x0096DB60
//   ?A0x6cb5dcbb::CCreatureAction_ScreamerIntoAggressive ctor).
// Class model: no engine header models this class; it is declared here (anonymous namespace) over the shared engine/CCombatActionBase.h, members
//   from the FableWin.pdb name set (ctor, Clone UBE, Initialise UAE, copy ctor, ??_G; dtor compiler-generated): it adds no data (sizeof 0x114, the
//   operator new size in Clone). Base prelude: the CCombatActionBase / CCreatureActionBase opt-ins of 0x0096DB60, whose class shares this one's
//   81-slot base vftable (retail 0x01296F14 v 0x01259BD4 differ only in slots 0, 11, 12, 73, 74). vtcheck: 81 slots, 0 mismatch.
// Unit (Option S owner, NF422 ctor-owned): this file holds every body of the class's out-of-line set; the thin rows 0x0062F380 Clone, 0x0062EAE0
//   Initialise (vftable slot 12) and 0x0062EB00 ??_G include it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_SCREAMER_VTABLE_PASS27
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"

namespace {
class CCreatureAction_HeroRangedWeaponUseDummy : public CCombatActionBase {
public:
    CCreatureAction_HeroRangedWeaponUseDummy(CThingCreatureBase& creature);   // 0x0062E9B0
    virtual CCreatureActionBase* Clone() const;                              // 0x0062F380 (vftable slot 11)
    virtual void Initialise();                                               // 0x0062EAE0 (vftable slot 12)
};
FABLE_STATIC_ASSERT(sizeof(CCreatureAction_HeroRangedWeaponUseDummy) == 0x114);

CCreatureAction_HeroRangedWeaponUseDummy::CCreatureAction_HeroRangedWeaponUseDummy(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 150, CSoundPair())
{
}

CCreatureActionBase* CCreatureAction_HeroRangedWeaponUseDummy::Clone() const
{
    return new CCreatureAction_HeroRangedWeaponUseDummy(*this);
}

void CCreatureAction_HeroRangedWeaponUseDummy::Initialise()
{
}
}
