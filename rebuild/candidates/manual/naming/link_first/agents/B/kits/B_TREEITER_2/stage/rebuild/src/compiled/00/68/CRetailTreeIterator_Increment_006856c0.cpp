// std map<EOpinionDeedType, bool> tree -- STLport 4.6 _tree.h iterator pre-increment (_Rb_global::_M_increment expanded)
// Leaf: ??E?$_Rb_tree_iterator@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@U?$_Const_traits@U?$pair@$$CBW4EOpinionDeedType@@_N@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006856C0, 62 bytes.
// Identity: only caller SetOpinionDeedMask 006821e0; Ego_r layout COpinionDeedMaskDef.DeedEnabled = map<EOpinionDeedType,bool>, read through CDefPointer<const COpinionDeedMaskDef> (FableWin.pdb): const_iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/EOpinionDeedType.h"
template std::_Rb_tree_iterator<std::pair<EOpinionDeedType const, bool >, std::_Const_traits<std::pair<EOpinionDeedType const, bool > > >& std::_Rb_tree_iterator<std::pair<EOpinionDeedType const, bool >, std::_Const_traits<std::pair<EOpinionDeedType const, bool > > >::operator++();
