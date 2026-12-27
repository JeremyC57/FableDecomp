// CCreatureAction_StartFillingTankard::CCreatureAction_StartFillingTankard(CThingCreatureBase& owner) -- the base action for the owner: speed -1, end time 0, the owner's random loaded "FILL_GLASS_INTO" animation, an empty sound pair, flags 0 / 0
// Leaf: ??0CCreatureAction_StartFillingTankard@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00842A80, 104 bytes (+ int3 padding), thiscall, `ret 4`. Vtable 0x01273D6C.
// Identity: CCreatureAction_StartFillingTankard::CCreatureAction_StartFillingTankard(CThingCreatureBase&) -- proven; evidence: it stores vtable 0x01273D6C whose RTTI is .?AVCCreatureAction_StartFillingTankard@@ :
//   CCreatureActionBase : CBaseObject : CBaseClass; FableWin.pdb name set holds ??0CCreatureAction_StartFillingTankard@@QAE@AAVCThingCreatureBase@@@Z; the literal
//   0x01273E84 is "FILL_GLASS_INTO". Family G044 (8 action constructors differing in class, literal and owner type; the propagated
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
#define FABLE_RETAIL_CCREATUREACTION_STARTFILLINGTANKARD_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_STARTFILLINGTANKARD_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_StartFillingTankard.h"
CCreatureAction_StartFillingTankard::CCreatureAction_StartFillingTankard(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, -1.0f, 0.0f, GetRandomAnimFromName(creature, "FILL_GLASS_INTO"), CSoundPair(), 0, 0)
{
}
