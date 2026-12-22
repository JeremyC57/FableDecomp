// std::list<CIntelligentPointer<CThing> >::erase(iterator position) -- STLport list erase: unlink the node, destroy its intelligent pointer through the virtual destructor, free the node, return the iterator to the next node
// Leaf: ?erase@?$list@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@2@U32@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B7CA0, 45 bytes (48 with padding), `ret 8` (__fastcall: the hidden
//   iterator result and the position by value on the stack; `this` unused).
// Identity: called from CTCVillage::RemoveThingAndUpdateCameraPoints 0x0065B6DD (landed; "the shared
//   list<CIntelligentPointer<CThing> > copy") and 0x0065DEBA; the landed std::list<CIntelligentPointer<CThing>>::remove
//   0x0065DE8A family. The element is the 8-byte polymorphic CIntelligentPointer<CThing> (16-byte nodes).
// Callees: the element's virtual destructor (slot 0, `push 0 ; call [eax]`: an explicit `~T()` on a polymorphic class
//   goes through the scalar deleting destructor with flag 0), free 0x00BFEA14 (STLport malloc node allocator).
// Shape: STLport 4.x `erase(iterator)` verbatim (`next = pos->_M_next; prev = pos->_M_prev; prev->_M_next = next;
//   next->_M_prev = prev; _Destroy(&n->_M_data); _M_node.deallocate(n, 1); return iterator(next);`).
// Label correction: catalogued as `ListNode_RemoveWithCallback`; the real routine is
//   list<CIntelligentPointer<CThing> >::erase(iterator).
// Form: explicit instantiation of the shared stlport/fable_containers.h template, as the landed 0x009E47E0.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
typedef std::list<CIntelligentPointer<CThing> > CThingPointerList;

template CThingPointerList::iterator CThingPointerList::erase(CThingPointerList::iterator);
