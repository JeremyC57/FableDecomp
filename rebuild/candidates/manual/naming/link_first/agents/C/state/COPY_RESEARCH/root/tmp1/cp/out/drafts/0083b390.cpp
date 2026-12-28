// CThingVillage::~CThingVillage() -- restore the CThingVillage vptr and tail-call ~CThingGameObject (CurrentGraphic is trivial)
// Leaf: ??1CThingVillage@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0083B390, 11 bytes: `mov dword ptr [ecx],012451BCh ; jmp 0x00838A00`. Called by the
//   ??_GCThingVillage 0x00529A40 (vftable 0x012451BC slot 0).
// Agent BEH21 (2026-12-06, PRIORITY beh21, with T3 nf374's port 0x005299C0): was the made-up free function ?Dtor@@YIXPAUC@@@Z over a stand-in
//   struct -> Ego_r.pdb (0x0082C5B0) + FableWin.pdb (0x027F6510) ??1CThingVillage@@UAE@XZ on engine/CThingVillage.h _OVERRIDES (virtual,
//   defined out of line: retail's ??_G calls it). Its base call binds Ego_r + FableWin ??1CThingGameObject@@UAE@XZ (0x00838A00, already bound
//   by 0x00529BA0 and a landed leaf) through engine/CThingGameObject.h _OVERRIDES; the vptr store binds ??_7CThingVillage@@6B@.
// Agent BEH22 (2026-12-06, landing beh21 ruling 1): the opt-in set is now exactly the CThingVillage ctor row's (0x005299C0: _OPERATORDELETE,
//   the three _CTOR declarations, _CURRENTGRAPHIC + CENGINEGRAPHIC_CTOR added), so both TUs see one CThingVillage definition; the dtor
//   bytes are unchanged (EQ 11). This TU's ??_GCThingVillage COMDAT (34 bytes, dtor inlined, calls ??3CThing@@KIXPAX@Z) is the copy
//   retail's linker discarded (R-LINKORDER-1, landing beh21 ruling 1; the four-condition record and DEBT line land with this row).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGVILLAGE_CTOR
#include "fable_string.h"
#define FABLE_RETAIL_CTHINGVILLAGE_OVERRIDES
#define FABLE_RETAIL_CTHINGVILLAGE_CURRENTGRAPHIC
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CThingVillage.h"

// Inline-budget: auto_inline(off) -- the deleting destructor 0x00529A40 calls this destructor (`call 0x0083B390`).
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
CThingVillage::~CThingVillage()
{
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
