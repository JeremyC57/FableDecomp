// CCreatureAction_DragonRearUpFull::CCreatureAction_DragonRearUpFull(CThingCreatureBase&, CThing&) -- combat action on a target with the SWORD_SWING sound pair (action code 250) and a default-constructed intelligent pointer member
// Leaf: ??0CCreatureAction_DragonRearUpFull@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00953120, length 106 bytes, `ret 8`.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetSoundPair (__fastcall) @ 0x008561A0,
//          CCombatActionBase::CCombatActionBase(owner, target, actionCode, const CSoundPair&) @ 0x00857F30,
//          CCharString::~CCharString @ 0x0099EAE0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Vtables: CCreatureAction_DragonRearUpFull 0x01293404, CIntelligentPointer 0x01238C6C (rtti-vtables.tsv).
// Shape: the landed SnapDragon/DragonLand base call (implicit "SWORD_SWING" CCharString temporary, CSoundPair through
//   the hidden pointer, string destroyed after the base); after the class vtable store the member pointer at +0x114 is
//   addressed once in edi: out-of-line base constructor, then the inline CIntelligentPointer constructor's vtable store.
// Class: engine/CCreatureAction_DragonRearUpFull.h; the retail CCombatActionBase is 0x114 bytes.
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
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_DRAGONREARUPFULL
#define FABLE_RETAIL_VT_CCREATUREACTION_DRAGONREARUPFULL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonRearUpFull.h"
CCreatureAction_DragonRearUpFull::CCreatureAction_DragonRearUpFull(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 250, GetSoundPair(owner, "SWORD_SWING"))
{
}
