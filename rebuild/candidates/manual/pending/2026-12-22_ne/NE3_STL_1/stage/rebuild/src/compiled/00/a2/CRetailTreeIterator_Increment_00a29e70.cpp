// std::_Rb_tree_iterator<std::pair<const unsigned long, CCountedPointer<C3DAnimation2> >, std::_Const_traits<...> >::operator++() -- STLport pre-increment
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@U?$_Const_traits@U?$pair@$$CBKV?$CCountedPointer@VC3DAnimation2@@@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A29E70.
// Identity: the _Nonconst_traits increment of the same map is landed at 0x00A29DA0, so this second body is the _Const_traits one.
// Form of the landed 0x0078E3F0.
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
class C3DAnimation2;
typedef std::pair<const unsigned long, CCountedPointer<C3DAnimation2> > CEntry;
template std::_Rb_tree_iterator<CEntry, std::_Const_traits<CEntry> >& std::_Rb_tree_iterator<CEntry, std::_Const_traits<CEntry> >::operator++();
