// CCreatureAction_StabbedToDeath::CCreatureAction_StabbedToDeath(CThingCreatureBase&) -- base CCreatureActionBase(owner, -1.0, 1.0, the owner's "STABBED_TO_DEAD" animation, the owner's "DEATH" sounds, 100, 250), own vtable
// Leaf: ??0CCreatureAction_StabbedToDeath@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087E7A0, length 135 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literals 0x01277C9C "DEATH", 0x01277C8C "STABBED_TO_DEAD"), the owner's
// vtable slot 89 (`call [eax+164h]`: the sound pair for a name, returned by value through a hidden pointer), GetTableAnimation(CThingCreatureBase*,
// const CCharString&) @ 0x006924B0 (register arguments), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*,
// const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0 (twice). Own vtable 0x01277B74.
// Shape: `ret 4`; a 0x10-byte frame: both names come from inline helpers returning a CCharString by value, so they are built before any argument
// is pushed (the sound name first: arguments are evaluated right to left), the sound pair is the hidden-pointer result slot, the two strings are
// destroyed after the base call in reverse order and the vtable store follows them.
// The PDB header (CCreatureAction_StabbedToDeath.h) flattens the base; modelled locally (retail CCreatureActionBase is 0xa8 bytes).
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_CCREATUREACTION_STABBEDTODEATH_VIRTUAL_MODEL
#define FABLE_RETAIL_STABTHING_PASS29
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_StabbedToDeath.h"
CCreatureAction_StabbedToDeath::CCreatureAction_StabbedToDeath(CThingCreatureBase& owner)
    : CCreatureActionBase(owner, -1.0f, 1.0f, GetRandomAnimFromName(owner, "STABBED_TO_DEAD"), owner.GetSoundPair("DEATH"), 100, 250)
{
}
