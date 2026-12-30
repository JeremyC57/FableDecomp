// back_insert_iterator<list<CIntelligentPointer<CThingAICreature>>>::operator=(const value_type& value) -- push a copy of the intelligent pointer onto the back of the list and return the iterator
// Leaf: ??4?$back_insert_iterator@V?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@std@@QAEAAV01@ABV?$CIntelligentPointer@VCThingAICreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C1E70, 82 bytes (+ int3 padding), thiscall `ret 4`, returns `this`.
// Callers: none by direct call (xref finds no call site; the copy_if output iterator of the
//   CThingSearchTools::GetAllThings<CThingAICreature, list, CThingFilter_HasBuildingAsHomeOrWork> family -- Ego_r.pdb
//   names a copy_if with this back_insert_iterator; the GetAllThings row 0x007BB660 calls list::push_back 0x006604EB).
// Callees: malloc @ 0x00BFEA0E (the STLport node allocator), CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10,
//   CBaseIntelligentPointer::GetPItem() @ 0x00A01B50, CBaseIntelligentPointer::SetPItem(CBaseObject*) @ 0x00A01B90
//   (all landed); CIntelligentPointer<CThingAICreature> vtable @ 0x0123E7E0.
// Layout: back_insert_iterator {container} (+0); STLport list {_M_node._M_data = header node}; node {next, prev, data}
//   = 0x10 bytes; CIntelligentPointer<T> {vptr, PData} = 8 bytes.
// Shape: STLport 4.x `container->push_back(value); return *this;` with push_back = insert(end(), x): end() is read
//   before the node is created, `_M_create_node` = allocate(1) + placement copy (null test on &node->_M_data), then the
//   four link stores in STLport order. The CIntelligentPointer copy constructor is `CBaseIntelligentPointer()` +
//   `CBaseObject* item = other.GetPItem(); SetPItem(item);` (FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL of engine/CIntelligentPointer.h):
//   the direct form `SetPItem(other.GetPItem())` swaps this/data between ebp and ebx.
// Label correction: the catalog `LinkedListNode_Create` is descriptive.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_SHOP_POINTER_COPY_LOCAL
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
template std::back_insert_iterator<std::list<CIntelligentPointer<CThingAICreature> > >&
std::back_insert_iterator<std::list<CIntelligentPointer<CThingAICreature> > >::operator=(const CIntelligentPointer<CThingAICreature>&);
