// std::_Rb_tree<NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>, ..>::_M_insert(x, y, value, w) -- a new node below y
// Leaf: ?_M_insert@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@2@0@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056D5C0, 191 bytes.
// Body: the shared template of stlport/fable_map.h, instantiated on the proven types.
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "stlport/fable_map.h"
namespace NUISystem { class CMenuEntry; class CComponent; }
template std::_Rb_tree_iterator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Nonconst_traits<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > > std::_Rb_tree<NUISystem::CMenuEntry *, std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *>, std::_Select1st<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> >, std::less<NUISystem::CMenuEntry *>, std::allocator<std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> > >::_M_insert(std::_Rb_tree_node_base *, std::_Rb_tree_node_base *, std::pair<NUISystem::CMenuEntry *const, NUISystem::CComponent *> const &, std::_Rb_tree_node_base *);
