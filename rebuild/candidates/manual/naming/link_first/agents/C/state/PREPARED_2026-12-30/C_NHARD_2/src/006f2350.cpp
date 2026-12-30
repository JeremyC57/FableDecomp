// std::map<unsigned long, CombatDialogueManager::TSpeechGroupInfo>::~map() -- the tree's destructor in place: clear, then the header node is freed
// Leaf: ??1?$map@KVTSpeechGroupInfo@CombatDialogueManager@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006F2350, 66 bytes.
// Name: the function erases through _M_erase 0x006EFC30, which is that of the map CombatDialogueManager::SpeechGroupInfoMap (Ego_r.pdb), so the type of the map is known.
// No call in Fable.exe leads here. The twin 0x006F19A0 is the destructor of the tree inside it. The empty body below gives the implicit destructor a definition to instantiate, as in the row 0x006F23E0.
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x006EFC30
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_map.h"
#include "engine/CombatDialogueManager.h"

template <class K, class V, class Compare, class A> std::map<K, V, Compare, A>::~map() { }

template std::map<unsigned long, CombatDialogueManager::TSpeechGroupInfo>::~map();
