// CCountedPointer<CCombatActionBase::CStrikeEvent>::DeleteData(void* data) -- the count block's per-type deleter: destroys the strike event (struck list, weapon pointer, helper name) and frees it
// Leaf: ?DeleteData@?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085B090, oracle length 50 bytes, static __fastcall (pointer in ecx).
// Retail bytes:  push esi ; mov esi,ecx ; test esi,esi ; je R ; free [esi+1Ch] (null-checked) ; lea ecx,[esi+14h] ; call ~CIntelligentPointer ;
//   lea ecx,[esi+4] ; call ~CCharString ; push esi ; call operator delete ; add esp,4 ; R: pop esi ; ret
// Name (LF6 link-first, 2026-12-19): Ego_r.pdb 0x0083AFB0 (one PDB set) ?DeleteData@?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@SIXPAX@Z; the constructor
//   CCountedPointer<CCombatActionBase::CStrikeEvent>::CCountedPointer 0x0085B250 stores 0x0085B090 as the count block's delete function. Was a free stand-in over a local model.
// Form: an explicit instantiation of the shared engine/CCountedPointer.h DeleteData (`delete static_cast<T*>(data)`), pick-any like every
//   other instance of the template; T is engine/CCombatActionBase.h's nested CStrikeEvent (COMBAT_POSSIBLE_STRIKE: the implicit destructor runs
//   StruckThingList's, PWeapon's and HelperPointName's destructors), with the include set of the landed CCombatActionBase::IsStrikeEvent 0x00856F80.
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
template void CCountedPointer<CCombatActionBase::CStrikeEvent>::DeleteData(void* data);
