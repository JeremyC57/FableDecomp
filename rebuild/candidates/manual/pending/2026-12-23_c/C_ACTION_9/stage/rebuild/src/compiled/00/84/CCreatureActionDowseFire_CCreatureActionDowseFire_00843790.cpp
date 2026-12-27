// Leaf: ??0CCreatureAction_DowseFire@@QAE@AAVCThingAICreature@@AAVCThingBuilding@@K@Z
// CCreatureAction_DowseFire::CCreatureAction_DowseFire(CThingAICreature*, CThingBuilding*, unsigned long) -- base CCreatureActionBase(owner, -1.0, 1.0, the owner's "STANDARD_SCARED" animation, zeroed sound, 0, 0), then PAICreature = owner, PBuilding = the building, FireNumber
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00843790, length 169 bytes (+ int3 padding), `ret 0Ch`. Vtable 0x01274D0C.
// Callees: CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("STANDARD_SCARED" @ 0x01273564), the owner's animation lookup 0x006924B0
// (`__fastcall`), CCreatureActionBase::CCreatureActionBase 0x00693B30, CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90.
// Shape: the literal's implicit CCharString temporary is built before the other base arguments (as the landed 0x008424F0 family);
// the two intelligent pointers are init-list members constructed from raw pointers (inline converting ctors: base ctor, derived
// vtable -- CIntelligentPointer<CThingAICreature> 0x0123E7E0, CIntelligentPointer<CThingBuilding> 0x01244344 -- SetPItem).
// Layout: PAICreature / PBuilding / FireNumber at retail +0xa8 / +0xb0 / +0xb8 (PDB +0xb4 / +0xbc / +0xc4).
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
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CCREATUREACTION_DOWSEFIRE_VIRTUAL_MODEL
#define FABLE_RETAIL_CREATURE_ACTION_COPY_LIFETIME
#define FABLE_RETAIL_CCREATUREACTION_DOWSEFIRE_CONSTRUCTORS
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_DowseFire.h"
CCreatureAction_DowseFire::CCreatureAction_DowseFire(CThingAICreature& creature, CThingBuilding& building, unsigned long fireNumber)
    : CCreatureActionBase(creature, -1.0f, 1.0f, GetRandomAnimFromName(creature, "STANDARD_SCARED"), CSoundPair(), 0, 0)
    , PAICreature(&creature)
    , PBuilding(&building)
    , FireNumber(fireNumber)
{
}
