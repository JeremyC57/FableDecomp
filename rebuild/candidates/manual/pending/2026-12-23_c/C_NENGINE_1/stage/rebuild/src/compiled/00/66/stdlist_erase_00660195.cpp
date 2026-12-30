// std::list<CCountedPointer<CVillageTaskPickCrops> >::erase(iterator position) -- STLport 4.6 single-node erase: unlink the node, release its counted pointer, free the node and return the iterator to the following node
// Leaf: ?erase@?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@2@U32@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00660195, 42 bytes, thiscall, `ret 8` (hidden iterator result and the iterator by value); size TU.
// Name: FableWin.pdb has this list's erase; the retail iterator is STLport's _List_iterator<T, _Nonconst_traits<T> >.
// Callees: CCountedPointer<CVillageTaskPickCrops>::ReleaseData 0x0065D533 (the element's inline destructor), free 0x00BFEA14.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY   // the destructor is { ReleaseData(); } inline, ReleaseData is called
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CVillageTaskPickCrops;
#pragma optimize("s", on)
template std::list<CCountedPointer<CVillageTaskPickCrops> >::iterator std::list<CCountedPointer<CVillageTaskPickCrops> >::erase(std::list<CCountedPointer<CVillageTaskPickCrops> >::iterator);
