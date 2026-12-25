// CCreatureAction_Die::CCreatureAction_Die(CThingCreatureBase&, bool) -- base CCreatureActionBase(owner, -1.0, 0.0, the owner's "STANDARD_DIE" animation, the owner's "DEATH" sounds, 100, 250), the flag byte, own vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008ED650, length 142 bytes (+ int3 padding). Label correction: the chunk/manifest name
// "CCreatureAction_StabbedToDeath" is propagated from the byte-similar 0x0087E7A0; the vtable stored here (0x01287FC4) is CCreatureAction_Die's
// (rtti-vtables.tsv, slot 0 = 0x008EDB90).
// Leaf: ??0CCreatureAction_Die@@QAE@AAVCThingCreatureBase@@_N@Z
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (literals 0x01277C9C "DEATH", 0x01280D14 "STANDARD_DIE"), the owner's
// vtable slot 89 (`call [eax+164h]`: the sound pair for a name, returned by value through a hidden pointer), GetTableAnimation(CThingCreatureBase*,
// const CCharString&) @ 0x006924B0 (register arguments), CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*,
// const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0 (twice). Own vtable 0x01287FC4.
// Shape: `ret 8`; the shape of CCreatureAction_StabbedToDeath's constructor 0x0087E7A0 plus the flag byte at +0xa8, an initialiser stored before the
// vtable store; a 0x10-byte frame: both names come from inline helpers returning a CCharString by value, so they are built before any argument
// is pushed (the sound name first: arguments are evaluated right to left), the sound pair is the hidden-pointer result slot, the two strings are
// destroyed after the base call in reverse order and the vtable store follows them.
// No engine header used (the PDB headers flatten the base); modelled locally (retail CCreatureActionBase is 0xa8 bytes).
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
#define FABLE_RETAIL_CCREATUREACTION_DIE
#define FABLE_RETAIL_ACTION_DIE_CLONE_PASS33
#define FABLE_RETAIL_CCREATUREACTION_DIE_RTTI_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_Die.h"
CCreatureAction_Die::CCreatureAction_Die(CThingCreatureBase& owner, bool violent)
    : CCreatureActionBase(owner, -1.0f, 0.0f, GetRandomAnimFromName(owner, "STANDARD_DIE"), owner.GetSoundPair("DEATH"), 100, 250)
    , Flip(violent)
{
}
