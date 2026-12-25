// CCreatureAction_ActivateQuest::CCreatureAction_ActivateQuest(CThingCreatureBase&, CThing*, const CCharString&, bool) -- base CCreatureActionBase(owner, zeroed CSoundPair, 0, 0), own vtable (0x012752C4), ScriptName copied from the string, LoadResources from the flag, PObjectToUse set to the thing
// Leaf: ??0CCreatureAction_ActivateQuest@@QAE@AAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00843F50, length 109 bytes (+ int3 padding).
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, const CSoundPair&, long, long) @ 0x00693C70,
// CCharString::CCharString(const CCharString&) @ 0x0099EC30, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the sound pair is zeroed through one register (eax, which also supplies the two `push 0`), the base arguments
// go right to left (0, 0, the pair, the owner); then the init-list members in declaration order: the string copy at
// +0xa8 (vtable stored just before its call), the flag byte at +0xac, and the CIntelligentPointer<CThing> at +0xad
// (base ctor, vtable 0x01238C6C, SetPItem(thing)). The arguments are read from their slots after the base call
// (name = arg 2, flag = arg 3, thing = arg 1). `ret 10h`: four arguments.
// Layout: byte-packed as the PDB header (engine/CCreatureAction_ActivateQuest.h: ScriptName +0xb4, LoadResources +0xb8,
// PObjectToUse +0xb9 -- 12 bytes high, the retail CCreatureActionBase being 0xa8 bytes); the shared header has
// the retail offsets +0xa8 / +0xac / +0xad.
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
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCREATUREACTION_ACTIVATEQUEST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ActivateQuest.h"
CCreatureAction_ActivateQuest::CCreatureAction_ActivateQuest(CThingCreatureBase& creature, CThing* object, const CCharString& scriptName, bool loadResources)
    : CCreatureActionBase(creature, CSoundPair(), 0, 0)
    , ScriptName(scriptName)
    , LoadResources(loadResources)
    , PObjectToUse(object)
{
}
