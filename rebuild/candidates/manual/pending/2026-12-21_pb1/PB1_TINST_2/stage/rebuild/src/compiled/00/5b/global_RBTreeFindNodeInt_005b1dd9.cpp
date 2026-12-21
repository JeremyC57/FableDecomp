// Leaf: ?_M_lower_bound@?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBJJ@std@@@2@ABJ@Z
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?BinarySearchTree_FindByIntKey@@YIPAUNode@@PAUTree@@PAXPAH@Z to ?_M_lower_bound
//   @?$_Rb_tree@JU?$pair@$$CBJJ@std@@U?$_Select1st@U?$pair@$$CBJJ@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJJ@std@@@2@@std@@ABEPAU
//   ?$_Rb_tree_node@U?$pair@$$CBJJ@std@@@2@ABJ@Z, the STLport 4.6.2 member spelling over the element type the caller fixes (no PDB set
//   names it at this address; descriptive_names line), which the landed caller(s) already bind (wrong binding). The body is the shared
//   STLport header's, emitted by an explicit instantiation (grade MATCH at HEAD probe); the row-local model is retired.
#include "engine/NUISystem_CUIState.h"
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
#pragma optimize("s",on)

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x005B1DD9 is.
template std::_Rb_tree_node<std::pair<long const, long> >* std::_Rb_tree<long, std::pair<long const, long>, std::_Select1st<std::pair<long const, long> >, std::less<long>, std::allocator<std::pair<long const, long> > >::_M_lower_bound(long const&) const;
