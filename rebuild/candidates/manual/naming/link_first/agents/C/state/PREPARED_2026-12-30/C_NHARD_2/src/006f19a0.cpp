// std::map<unsigned long, CombatDialogueManager::TSpeechGroupInfo>: the tree's destructor -- clear, then the header node is freed
// Leaf: ??1?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F19A0, 66 bytes.
// Name: the function erases through _M_erase 0x006EFC30, which is that of the map CombatDialogueManager::SpeechGroupInfoMap (Ego_r.pdb), so the type of the tree is known.
// No call in Fable.exe leads here. The twin 0x006F2350 is the destructor of the map around it.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x006EFC30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_map.h"
#include "engine/CombatDialogueManager.h"

typedef std::pair<const unsigned long, CombatDialogueManager::TSpeechGroupInfo> SpeechGroup;
template std::_Rb_tree<unsigned long, SpeechGroup, std::_Select1st<SpeechGroup>, std::less<unsigned long>, std::allocator<SpeechGroup> >::~_Rb_tree();
