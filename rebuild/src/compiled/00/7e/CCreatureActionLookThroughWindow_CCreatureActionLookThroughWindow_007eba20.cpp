// CCreatureAction_LookThroughWindow::CCreatureAction_LookThroughWindow(CThingCreatureBase& owner) -- the base action for the owner: speed -1, end time 0.5f, the owner's random loaded "ST_HOMICIDAL_INTRO" animation, an empty sound pair, flags 0 / 0
// Leaf: ??0CCreatureAction_LookThroughWindow@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007EBA20, 99 bytes, thiscall, `ret 4`. Vtable 0x01270FBC.
// Identity (proven): it stores vtable 0x01270FBC whose RTTI is .?AVCCreatureAction_LookThroughWindow@@; Ego_r.pdb ??0CCreatureAction_LookThroughWindow@@QAE@AAVCThingCreatureBase@@@Z
//   (donor 0x007E57D0); the literal 0x012710D4 is "ST_HOMICIDAL_INTRO"; only caller CTCActionUseWindow::OnActionUse 0x007EBAB0 (landed).
// Callees: CCharString::CCharString(const char*, long) 0x0099EBF0, CCreatureActionBase::GetRandomAnimFromName(const
//   CThingCreatureBase&, const CCharString&) 0x006924B0 (`__fastcall`), CCreatureActionBase::CCreatureActionBase(
//   CThingCreatureBase&, float, float, const CAnimationEntry&, const CSoundPair&, long, long) 0x00693B30,
//   CCharString::~CCharString() 0x0099EAE0.
// Shape (family K028, representative 0x007EBA20): the landed G044 constructor 0x00842AF0 with a nonzero end time; with no
//   shared zero for the float VC7.1 builds the CSoundPair() temporary before its address is pushed.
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
#define FABLE_RETAIL_CCREATUREACTION_LOOKTHROUGHWINDOW_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_LOOKTHROUGHWINDOW_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_LookThroughWindow.h"
CCreatureAction_LookThroughWindow::CCreatureAction_LookThroughWindow(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, -1.0f, 0.5f, GetRandomAnimFromName(creature, "ST_HOMICIDAL_INTRO"), CSoundPair(), 0, 0)
{
}
