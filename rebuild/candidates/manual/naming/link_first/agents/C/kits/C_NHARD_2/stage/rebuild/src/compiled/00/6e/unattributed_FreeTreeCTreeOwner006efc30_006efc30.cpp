// std::map<unsigned long, CombatDialogueManager::TSpeechGroupInfo>: the tree's _M_erase(node) -- frees the nodes below, right side by recursion, left side by the loop
// Leaf: ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006EFC30, oracle length 51 bytes.
// Form: as row 0x00824830 (the same template function), the types as in row 0x008AEED0, shared headers.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_map.h"
#include "engine/CombatDialogueManager.h"
template void std::_Rb_tree<unsigned long, std::pair<unsigned long const, CombatDialogueManager::TSpeechGroupInfo>, std::_Select1st<std::pair<unsigned long const, CombatDialogueManager::TSpeechGroupInfo> >, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, CombatDialogueManager::TSpeechGroupInfo> > >::_M_erase(std::_Rb_tree_node<std::pair<unsigned long const, CombatDialogueManager::TSpeechGroupInfo> > *);
