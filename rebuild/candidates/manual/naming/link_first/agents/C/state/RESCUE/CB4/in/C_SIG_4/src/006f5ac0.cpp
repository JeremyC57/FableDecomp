// Leaf: ??0CCreatureAction_HobbeSpellcasterFire@@QAE@XZ
// CCreatureAction_HobbeSpellcasterFire::CCreatureAction_HobbeSpellcasterFire() -- base CCreatureAction_GenericFireProjectileWeapon() then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F5AC0, oracle length 18 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CCreatureAction_GenericFireProjectileWeapon::CCreatureAction_GenericFireProjectileWeapon ; mov dword ptr [esi],offset CCreatureAction_HobbeSpellcasterFire::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor of a polymorphic class with no members of its own to initialise: the base
// constructor @ 0x008BFA40 runs, then the compiler stores this class's vtable (0x01263E3C
// -- named through rebuild/manifest/rtti-vtables.tsv) and returns `this`. One of 57
// bodies of this shape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_GENERICFIREPROJECTILEWEAPON_DEFAULTCTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_GenericFireProjectileWeapon.h"

class CCreatureAction_HobbeSpellcasterFire : public CCreatureAction_GenericFireProjectileWeapon { public:
    virtual void PerformAction();                        // slot 3: 0x008C9C80
    virtual CCreatureActionBase* Clone() const;          // slot 11: 0x006F88E0
    CCreatureAction_HobbeSpellcasterFire();
};

inline CCreatureAction_HobbeSpellcasterFire::CCreatureAction_HobbeSpellcasterFire()
    : CCreatureAction_GenericFireProjectileWeapon()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CCreatureAction_HobbeSpellcasterFire(); }
#pragma inline_depth()
}
