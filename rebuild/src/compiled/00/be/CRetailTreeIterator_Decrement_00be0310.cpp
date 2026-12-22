// std map<long, CEngineStaticMapFileBlockManager::CFileBlock> tree -- STLport 4.6 _tree.h iterator pre-decrement (_Rb_global::_M_decrement expanded)
// Leaf: ??F?$_Rb_tree_iterator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAEAAU01@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE0310, 79 bytes.
// Identity: only caller 00be0bf0 (landed, binds this name); Ego_r layout CEngineStaticMapFileBlockManager.Blocks
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ADDREQUEST
#include "stlport/fable_map.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
template std::_Rb_tree_iterator<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock >, std::_Nonconst_traits<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock > > >& std::_Rb_tree_iterator<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock >, std::_Nonconst_traits<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock > > >::operator--();
