// std::list<CCountedPointer<CVillageTaskPatrol> >::erase(iterator position) -- STLport 4.6 single-node erase: unlink the node, release its counted pointer, free the node and return the iterator to the following node
// Leaf: ?erase@?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskPatrol@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066016B, 42 bytes, thiscall, `ret 8` (hidden iterator result and the iterator by value); size TU.
// Name: FableWin.pdb has this list's erase; the retail iterator is STLport's _List_iterator<T, _Nonconst_traits<T> >.
// Callees: CCountedPointer<CVillageTaskPatrol>::ReleaseData 0x0065D507 (the element's inline destructor), free 0x00BFEA14.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskPatrol;
#pragma optimize("s", on)
template std::list<CCountedPointer<CVillageTaskPatrol> >::iterator std::list<CCountedPointer<CVillageTaskPatrol> >::erase(std::list<CCountedPointer<CVillageTaskPatrol> >::iterator);
