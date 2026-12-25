// CCreatureAction_GetItemOutOfPocket::CCreatureAction_GetItemOutOfPocket(CThingCreatureBase&, long) -- creature action playing a random loaded "ST_GET_ITEM_OUT_OF_POCKET" animation (speeds -1.0/0.5, silent sound pair) for an item def index
// Leaf: ??0CCreatureAction_GetItemOutOfPocket@@QAE@AAVCThingCreatureBase@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00945410, length 109 bytes, `ret 8`. Vtable 0x01292BC4.
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, GetRandomLoadedAnim (__fastcall: owner in ecx,
//          name in edx) @ 0x006924B0, CCreatureActionBase::CCreatureActionBase(owner, float, float, CAnimationEntry*,
//          const CSoundPair&, long, long) @ 0x00693B30, CCharString::~CCharString @ 0x0099EAE0.
// Shape: the implicit literal temporary is built first and re-addressed with `lea`; one eax zero serves the two long
//   pushes and the CSoundPair constructor; after the string dies the vtable store and the ItemDefIndex initialiser
//   (second argument slot).
// Layout: Ego_r.pdb puts ItemDefIndex at +0xb4 (PDB CCreatureActionBase 0xb4 bytes, retail 0xa8): +0xa8 here; no
//   engine header exists for this class.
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
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThing.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_GetItemOutOfPocket.h"
CCreatureAction_GetItemOutOfPocket::CCreatureAction_GetItemOutOfPocket(CThingCreatureBase& owner, long itemDefIndex)
    : CCreatureActionBase(owner, -1.0f, 0.5f, GetRandomAnimFromName(owner, "ST_GET_ITEM_OUT_OF_POCKET"), CSoundPair(), 0, 0)
    , ItemDefIndex(itemDefIndex)
{
}
