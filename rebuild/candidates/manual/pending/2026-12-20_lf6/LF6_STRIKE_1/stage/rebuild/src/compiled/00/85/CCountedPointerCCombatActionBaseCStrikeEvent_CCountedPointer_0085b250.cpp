// CCountedPointer<CCombatActionBase::CStrikeEvent>::CCountedPointer(CCombatActionBase::CStrikeEvent* data) -- adopt data: a fresh count block (count 1, the per-type deleter, the object) when data is set
// Leaf: ??0?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@QAE@PAVCStrikeEvent@CCombatActionBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085B250, oracle length 78 bytes, thiscall `ret 4`.
// Name (LF6 link-first, 2026-12-19): Ego_r.pdb 0x0083B5B0 (one PDB set) ??0?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@QAE@PAVCStrikeEvent@CCombatActionBase@@@Z; the retail callers bind
//   0x0085B250 under it (link probe wrong binding: they bound the pick-any copy in 0x00859A70). Was a local {object, count block} stand-in constructor.
// Form: the in-class (T*) constructor of the shared engine/CCountedPointer.h, explicitly instantiated (pick-any like every other instance of the
//   template), as LF2_CPTRCTOR_1. FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter DeleteData (0x0085B090, this kit) an external.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_VIRTUALS
#define FABLE_RETAIL_CTHINGPHYSICAL_VIRTUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_COMBAT_POSSIBLE_STRIKE
#define FABLE_RETAIL_CCOMBATACTIONBASE_GETPACTIVESTRIKEEVENT_INLINE
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatActionBase_STLHelpers.h"
#include "engine/CCountedPointer.h"
template CCountedPointer<CCombatActionBase::CStrikeEvent>::CCountedPointer(CCombatActionBase::CStrikeEvent* data);
