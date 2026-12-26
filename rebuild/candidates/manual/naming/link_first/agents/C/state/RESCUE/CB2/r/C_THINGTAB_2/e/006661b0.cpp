// CThingCreatureBase::~CThingCreatureBase() -- clear the mode-manager and debug-text pointers, then the members die in reverse order (the unsheathe-item pointer, the combat debug primitive handles, the body reorienter, the creature-interaction and current-action counted pointers, the queued-action list, the last-attacker pointer, the creature def, the collision debug handles) and ~CThingGameObject runs
// Leaf: ??1CThingCreatureBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006661B0, 348 bytes, thiscall, no frame; ends `jmp ~CThingGameObject` (0x00838A00).
// Identity (proven): the first store is vtable 0x0125AC0C (RTTI .?AVCThingCreatureBase@@ : CThingGameObject : CThingPhysical :
//   CThing ...); callers are that vtable's slot-0 ??_G 0x0066A6F0 (call at 0x0066A6F3) and the tail jumps of the two derived
//   destructors ~CThingPlayerCreature (0x006AA2CC) and ~CThingAICreature (0x00832259, the landed 0x008320C0 names this
//   address ??1CThingCreatureBase@@UAE@XZ); Ego_r.pdb has ??1CThingCreatureBase@@UAE@XZ. The catalog label
//   CThingGameObject_Finalize is a propagated guess.
// Callees: ~CBaseIntelligentPointer 0x00A01C10 (twice), free 0x00BFEA14 (vector storage, list sentinel), each
//   CEnginePrimitiveHandle's slot-0 destructor (`push 0 ; call [vt]`), ~CThingBodyReorienter 0x00863790 + operator delete
//   0x00BFE9BC (boost::checked_delete through scoped_ptr), the counted pointers' DeleteFunc + operator delete,
//   std::_List_base<CCountedPointer<CCreatureActionBase> >::clear 0x00669B50 (out of line), the def's slot-1 Delete,
//   ~CThingGameObject 0x00838A00 (tail jump).
// Shape: the user body is only `PTCModeManager = 0; DebugText = 0;`; everything else is the implicit member destruction from
//   the real class texts -- STLport ~vector (_Destroy loop + _Vector_base free), ~_List_base (clear() out of line, as _list.c
//   has it, then the sentinel free), engine/CCountedPointer.h (release, then Data = 0 / Info = 0), engine/CDefPointer.h,
//   boost::scoped_ptr / checked_delete (Ego_r: __fastcall). First probe.
// Layout: Ego_r.pdb CThingCreatureBase at STLport sizes (Dinkumware vector 16 -> 12, list 12 -> 4): LastMessageEventICreatedID
//   +0xD0 (Ego_r 0xE8) ... DebugText +0x158 (Ego_r 0x180). engine/CThingCreatureBase.h / CThingGameObject.h flatten the vptr,
//   so CThingGameObject is a polymorphic 0xD0-byte local base; CEnginePrimitiveHandle (8 bytes, virtual dtor: Ego_r has
//   ??_GCEnginePrimitiveHandle@@UAEPAXI@Z) and CThingBodyReorienter (non-virtual ??1, size immaterial here) are reduced models.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"

CThingCreatureBase::~CThingCreatureBase()
{
    PTCModeManager = 0;
    DebugText = 0;
}