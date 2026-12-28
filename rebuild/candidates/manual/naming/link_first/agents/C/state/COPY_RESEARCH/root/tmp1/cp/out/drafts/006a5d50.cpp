// CThingPhysical::~CThingPhysical() -- store the physical-thing vtable, take the thing off the thing manager's physical list, destroy the two creator pointers and the health-over-time list, then ~CThing
// Leaf: ??1CThingPhysical@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A5D50, 62 bytes, thiscall, tail `jmp ~CThing` 0x004C8310.
// Identity (proven): the first store is vtable 0x01244E84 (RTTI .?AVCThingPhysical@@ : CThing : CClass : CBaseObject : CBaseClass);
//   Ego_r.pdb / FableWin.pdb ??1CThingPhysical@@UAE@XZ (a user dtor: the store and the RemoveFromPhysicalList body). Callers: the
//   slot-0 `??_G` 0x005297D0 of 0x01244E84 and the derived dtors' tail jumps (the landed ~CThingGameObject 0x00838A00 binds this
//   spelling). The catalog label CTCFishingSpot::~CTCFishingSpot is propagated; the landed ??_G binds the stand-in
//   `?Destroy@CEngineSubPrimitiveGameMesh@@QAEXXZ` (NAME_FIXES.tsv).
// Callees: CThingManager::RemoveFromPhysicalList(CThingPhysical&) 0x0051DFE0 (Ego_r / FableWin
//   ?RemoveFromPhysicalList@CThingManager@@QAEXAAVCThingPhysical@@@Z; called only here: the landed 0x00838A00 donor-order proof) on
//   CThing::PCurrentThingManager 0x013B8A1C (private static, through the protected inline CThing::GetThingManager()),
//   CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (x2), std::_List_base<CThingPhysical::CHealthOverTimeHelper>::
//   ~_List_base 0x005283C0 (clear inlined, out of line; its ~list thunk 0x00528C40 jumps to it), CThing::~CThing 0x004C8310 (tail).
// Layout: engine/CThingPhysical.h retail offsets (sizeof 0xC0): HealthOverTimeEffects +0x98, Scale +0x9C, PLastCreator +0xA0, POriginalCreator +0xA8,
//   MaxHealth +0xB0, Health +0xB4, CanComeBetweenCameraAndObservedThing +0xB8, the bit-field byte +0xBC.
// Shape: own vtable store, the user body `GetThingManager().RemoveFromPhysicalList(*this);`, the members in reverse order (the
//   real STLport 4.6 list text: VC7.1 keeps this instantiation's ~_List_base out of line), the base dtor as the tail.
// Agent BEH23 (2026-12-06, the 0x004C9030 unit; T3 nf310's 0x006A5D50 binder): off the local CThing / CThingPhysical polymorphic chain (its
//   public virtual ~CThing bound ??1CThing@@UAE@XZ) onto engine/CThingPhysical.h with the ctor row 0x005296B0's opt-in set, so both TUs see
//   one CThingPhysical: CThing.h _DTOR (the tail jump binds Ego_r + FableWin ??1CThing@@MAE@XZ, protected) and _GETTHINGMANAGER (the
//   protected inline GetThingManager), CThingPhysical.h _OVERRIDES (declares ~CThingPhysical) and _HEALTHOVERTIMEEFFECTS.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTHINGMANAGER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_REMOVEFROMPHYSICALLIST
#include "fable_string.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingManager.h"

// Inline-budget: noinline -- the deleting destructor 0x005297D0 calls this destructor (`call 0x006A5D50`); without it the ??_G of this unit expands it.
//   Not auto_inline(off): the implicit ~CIntelligentPointer<CThingPhysical> is first used here and would take that state too, so its 5-byte copy
//   (`jmp ~CBaseIntelligentPointer`) would be called where Fable.exe calls 0x00A01C10 itself.
#ifdef _MSC_VER
__declspec(noinline)
#endif
CThingPhysical::~CThingPhysical()
{
    GetThingManager().RemoveFromPhysicalList(*this);
}
