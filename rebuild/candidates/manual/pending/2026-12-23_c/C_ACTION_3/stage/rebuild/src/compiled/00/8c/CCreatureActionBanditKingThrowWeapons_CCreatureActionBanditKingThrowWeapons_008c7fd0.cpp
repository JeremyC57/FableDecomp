// Leaf: ??0CCreatureAction_BanditKingThrowWeapons@@QAE@AAVCThingCreatureBase@@0@Z
// CCreatureAction_BanditKingThrowWeapons::CCreatureAction_BanditKingThrowWeapons(CThingCreatureBase&, CThingCreatureBase&) -- base CCreatureActionBase(owner, -1.0, 0.75, the owner's "BK_THROW_WEAPONS" animation, zeroed sound, 0, 0), then Target = the second argument
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C7FD0, length 175 bytes (+ int3 padding). Vtable 0x0128193C (rtti-vtables.tsv);
// Target is a CIntelligentPointer<CThingCreatureBase> (vtable 0x0123E7D8) at retail +0xa8 (PDB +0xb4: the PDB base is 0xc larger).
// Callees: CCharString::CCharString 0x0099EBF0 / ::~CCharString 0x0099EAE0, the owner's animation lookup by name 0x006924B0
// (`__fastcall`), CCreatureActionBase::CCreatureActionBase 0x00693B30, CBaseIntelligentPointer ctor 0x00A01B10, SetPItem 0x00A01B90,
// GetPItem 0x00A01B50, ~CBaseIntelligentPointer 0x00A01C10.
// Shape: the literal's CCharString temporary is built before every other base argument (GOTCHAS); the member is default-constructed
// in the init list and assigned in the body from a converted temporary (`Target = CIntelligentPointer(target)`: temporary ctor,
// SetPItem, GetPItem, the member's SetPItem, temporary dtor) -- the temporary reuses the dead string slot.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 71 slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTION_BANDITKINGTHROWWEAPONS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_BanditKingThrowWeapons.h"
CCreatureAction_BanditKingThrowWeapons::CCreatureAction_BanditKingThrowWeapons(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCreatureActionBase(owner, -1.0f, 0.75f, GetRandomAnimFromName(owner, "BK_THROW_WEAPONS"), CSoundPair(), 0, 0)
{
    Target = CIntelligentPointer<CThingCreatureBase>(&target);
}
