// CCreatureAction_YellOverHere::CCreatureAction_YellOverHere(CThingAICreature& owner) -- the base action for the owner: speed -1, end time 0, the owner's random loaded "ST_CALL_OVER" animation, an empty sound pair, flags 0 / 0
// Leaf: ??0CCreatureAction_YellOverHere@@QAE@AAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008421E0, 104 bytes (+ int3 padding), thiscall, `ret 4`. Vtable 0x0127331C.
// Identity: CCreatureAction_YellOverHere::CCreatureAction_YellOverHere(CThingAICreature&) -- proven; evidence: it stores vtable 0x0127331C whose RTTI is .?AVCCreatureAction_YellOverHere@@ :
//   CCreatureActionBase : CBaseObject : CBaseClass; FableWin.pdb name set holds ??0CCreatureAction_YellOverHere@@QAE@AAVCThingAICreature@@@Z; the literal
//   0x01273434 is "ST_CALL_OVER". Family G044 (8 action constructors differing in class, literal and owner type; the propagated
//   label "CCreatureAction_AlertToPlayer::CCreatureAction_AlertToPlayer" is right only for 0x00842300).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCreatureActionBase::GetRandomAnimFromName(const
//   CThingCreatureBase&, const CCharString&) 0x006924B0 (`__fastcall` protected static of FableWin.pdb; it thunks onto
//   CThingCreatureBase::GetRandomLoadedAnimFromName(name, true) 0x00662FA0), CCreatureActionBase::CCreatureActionBase(
//   CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30 (FableWin.pdb),
//   CCharString::~CCharString() 0x0099EAE0.
// Shape: the literal converts to a CCharString temporary before any argument is pushed and dies after the base call; the
//   CSoundPair() temporary's two zero words are stored after its address is pushed; no EH frame (built without /GX).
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
#define FABLE_RETAIL_CCREATUREACTION_YELLOVERHERE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_YELLOVERHERE_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingAICreature.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_YellOverHere.h"
CCreatureAction_YellOverHere::CCreatureAction_YellOverHere(CThingAICreature& creature)
    : CCreatureActionBase(creature, -1.0f, 0.0f, GetRandomAnimFromName(creature, "ST_CALL_OVER"), CSoundPair(), 0, 0)
{
}
