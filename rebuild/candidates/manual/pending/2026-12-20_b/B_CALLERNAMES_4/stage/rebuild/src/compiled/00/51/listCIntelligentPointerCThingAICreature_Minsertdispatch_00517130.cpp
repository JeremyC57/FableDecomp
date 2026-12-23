// std::list<CIntelligentPointer<CThingAICreature> >::_M_insert_dispatch(iterator pos, const_iterator first, const_iterator last, const __false_type&) -- STLport 4.6 range insert: a copy of every element before pos
// Leaf: ??$_M_insert_dispatch@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@@?$list@V?$CIntelligentPointer@VCThingAICreature@@@@V?$allocator@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@std@@QAEXU?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Nonconst_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@1@U?$_List_iterator@V?$CIntelligentPointer@VCThingAICreature@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThingAICreature@@@@@std@@@1@1ABU__false_type@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00517130, 98 bytes, thiscall `ret 10h`. Callees: malloc 0x00BFEA0E, CBaseIntelligentPointer ctor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90.
// Callers: the list copy constructor 0x00519420 and 0x00518BC8.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // the size body of the table's ??_G 0x004D6931
#define FABLE_RETAIL_STLP_LIST_INSERT_DISPATCH_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
typedef std::list<CIntelligentPointer<CThingAICreature> > TList;
template void TList::_M_insert_dispatch<TList::const_iterator>(TList::iterator, TList::const_iterator, TList::const_iterator, const std::__false_type&);
