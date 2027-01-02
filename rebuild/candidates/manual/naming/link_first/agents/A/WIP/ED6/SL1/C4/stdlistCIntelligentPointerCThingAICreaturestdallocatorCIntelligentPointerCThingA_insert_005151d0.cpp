// std::list<CIntelligentPointer<CThingAICreature>,std::allocator<CIntelligentPointer<CThingAICreature> > >::insert(iterator position, const CIntelligentPointer<CThingAICreature>& x) -- STLport list insert: build a node holding a copy of the creature pointer and link it before position, return an iterator to it
// Leaf: ?insert@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@2@U32@ABV?$CIntelligentPointer@VCThingAICreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005151D0, 79 bytes, `ret 0Ch` (thiscall: the hidden iterator result, position,
//   the value reference; `this` is never read -- the node allocator is empty).
// Caller: 0x006604FC. Element: CIntelligentPointer<CThingAICreature> (8 bytes: vptr + item), vtable 0x0123E7E0 -- the
//   landed CThingAICreature constructor 0x00831F80 names that vtable. Node = 0x10 bytes. Catalog label
//   "ListWrapper_InsertElement" is descriptive.
// Callees: malloc @ 0x00BFEA0E; CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, ::GetPItem() const
//   @ 0x00A01B50, ::SetPItem(CBaseObject*) @ 0x00A01B90.
// Shape: STLport `insert(pos, x) { _Node* tmp = _M_create_node(x); n = pos._M_node; p = n->_M_prev; tmp->_M_next = n;
//   tmp->_M_prev = p; p->_M_next = tmp; n->_M_prev = tmp; return tmp; }`; _M_create_node's placement copy runs the
//   pointer's inline copy constructor (base ctor, derived vtable store, `SetPItem(x.GetPItem())`) behind the null
//   test; the iterator (user constructors) comes back through the hidden pointer.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32     // the deleting destructor 0x004D6931 is compiled for size
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
template std::_List_iterator<CIntelligentPointer<CThingAICreature>, std::_Nonconst_traits<CIntelligentPointer<CThingAICreature> > > std::list<CIntelligentPointer<CThingAICreature>, std::allocator<CIntelligentPointer<CThingAICreature> > >::insert(std::_List_iterator<CIntelligentPointer<CThingAICreature>, std::_Nonconst_traits<CIntelligentPointer<CThingAICreature> > >, CIntelligentPointer<CThingAICreature> const &);
