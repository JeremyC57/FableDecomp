// std::for_each(_List_const_iterator first, _List_const_iterator last, CGetActiveStrikeEventThatIsFirstToFinish func) over
//   CCombatActionBase::StrikeEvents -- among the strike events active on the functor's frame, keeps the one that ends first.
// Leaf: ??$for_each@V?$_List_const_iterator@V?$_List_val@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@V?$allocator@V?$CCountedPointer@VCStrikeEvent@CCombatActionBase@@@@@std@@@std@@@std@@VCGetActiveStrikeEventThatIsFirstToFinish@?A0x
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085A960, 82 bytes (+ padding), `__fastcall` (YI) `ret 14h`: the functor result through the
//   hidden pointer in ecx, both iterators and the 12-byte functor on the stack. Callers: the const CCombatActionBase strike-event
//   queries (0x00856E10, 0x00856F00, 0x00856F80, 0x00856FE0, 0x00857070, 0x008570D0, 0x00857150, 0x00857D10).
// Self: FableWin.pdb 0x0282EE40 (one PDB for this spelling; Ego_r 0x0083AD80 names the `_For_each` /
//   `_List_unchecked_const_iterator` form of the same instance). The `?A0x` hash is per TU (retail ad05d24c).
// Port (agent BEH40): the row-local SListNode / CListIterator / CCountedPointer / CStrikeEvent / functor models are gone. The
//   iterator, functor and for_each declaration are engine/CCombatActionBase_STLHelpers.h; the for_each body is STLport's
//   (stlport/fable_algorithm.h FABLE_RETAIL_STLP_FOR_EACH_BODY); operator() is the functor's (FABLE_RETAIL_STRIKE_EVENT_FOR_EACH_BODY)
//   on CStrikeEvent::IsActive (Ego_r 0x008362B0 + FableWin 0x02823490, CCombatActionBase.h FABLE_RETAIL_COMBAT_STRIKE_EVENT_ISACTIVE):
//   through the member the event stays in edx and the end frame in esi, as retail.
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
#define FABLE_RETAIL_COMBAT_STRIKE_EVENT_ISACTIVE
#define FABLE_RETAIL_STRIKE_EVENT_FOR_EACH_BODY
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "engine/CThingGameObject.h"
#include "engine/CThingCreatureBase.h"
#include "stlport/fable_algorithm.h"
#include "engine/CCombatActionBase_STLHelpers.h"

template CGetActiveStrikeEventThatIsFirstToFinish FABLE_FASTCALL std::for_each(CStrikeEventConstIterator, CStrikeEventConstIterator,
    CGetActiveStrikeEventThatIsFirstToFinish);
