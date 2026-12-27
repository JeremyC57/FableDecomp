// Leaf: ??0CCreatureAction_ShowLove@@QAE@AAVCThingAICreature@@@Z
// CCreatureAction_ShowLove::CCreatureAction_ShowLove(CThingAICreature&) -- base CCreatureActionBase(owner, -1.0, 0.0, the owner's random loaded "STANDARD_EXCITED" animation, zeroed CSoundPair, 0, 0), own vtable (0x01274F4C), the creature pointer member at +0xa8 set to the owner
// Label: the manifest row says CCreatureAction_AddRealObjectToInventory (propagated); the stored vtable 0x01274F4C is CCreatureAction_ShowLove (rtti-vtables.tsv).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008438C0, length 124 bytes.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, the random-loaded-animation lookup @ 0x006924B0
// (`__fastcall`: ecx owner, edx name; a thunk onto CThingCreatureBase::GetRandomLoadedAnimFromName(name, true) @ 0x00662FA0),
// CCreatureActionBase::CCreatureActionBase(CThingCreatureBase*, float, float, CAnimationEntry*, const CSoundPair&, long, long)
// @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
// CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// Shape: the animation name is an implicit conversion temporary built first and re-addressed with `lea`; the owner is kept
// in ebx because it is needed again after the base constructor (SetPItem), which frees edi/eax to carry the shared zero of
// the sound pair; base arguments right to left (0, 0, the sound pair, the lookup, 0.0f as `push edi` (the shared zero register), -1.0f, the owner); then the vtable
// and the CIntelligentPointer<CThingAICreature> member at +0xa8 (base ctor, vtable 0x0123E7E0, SetPItem(owner)). `ret 4`.
// Layout: retail CCreatureActionBase is 0xa8 bytes; the class is in its shared header.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's 70 slots.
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
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCREATUREACTION_SHOWLOVE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_SHOWLOVE_CTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE_ANIMCTOR
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_ShowLove.h"
CCreatureAction_ShowLove::CCreatureAction_ShowLove(CThingAICreature& creature)
    : CCreatureActionBase(creature, -1.0f, 0.0f, GetRandomAnimFromName(creature, "STANDARD_EXCITED"), CSoundPair(), 0, 0)
    , PAICreature(&creature)
{
}
