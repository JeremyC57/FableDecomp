// std::_Rb_tree<long, std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock>, ...>::~_Rb_tree() -- STLport 4.6 _tree.h destructor:
//   clear() inline (when the tree holds nodes, _M_erase 0x00B441F0 on the root, then the header's left / parent / right reset and the count
//   zeroed), then the inline _Rb_tree_base destructor frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@JU?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Select1st@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B44290, 66 bytes, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1, B_RTREEDTOR_1, ruling R-B1-2): the tree type is the proven callee's: 0x00B441F0 is _M_erase of
//   map<long, CEngineStaticMapFileBlockManager::CFileBlock> (CEngineStaticMapFileBlockManager::Blocks, Ego_r.pdb; the landed manager
//   destructor 0x00B443B0 calls it). Retail holds two byte-identical bodies over that callee, 0x00B44290 and 0x00B44320 (no identical-code
//   folding): STLport's ~_Rb_tree and the map's destructor (map holds the tree as its member _M_t, so ~map inlines this whole body).
// Order (R-B1-2 step 2): (a) the PDB name sets hold no STL instance names, and the FableWin.pdb compiland (Engine_World_Map.obj, a Dinkumware
//   debug build) lists the manager destructor before ~map and ~_Tree, unlike retail, so its order does not carry over; (b) $MAP has no name
//   at either address; (c) retail neighbours decide it: this body follows the same tree's clear() at 0x00B44250 (calls 0x00B441F0; landed
//   under the stand-in CTCCarryable_OnKill), while 0x00B44320 directly follows map<long, CFileBlock>::map() 0x00B442E0 (agree_pdb): VC7.1
//   emitted the container's constructor and destructor together (likewise map<CCharString, CBankInfo>::map 0x009AC1C0 / 0x009AC200).
//   Lower = ~_Rb_tree, higher = ~map (descriptive_names.tsv lines: STL instance names are descriptive-by-library).
// Was the stand-in ??1CRetailTree_erase00b441f0@@QAE@XZ over a local node model, shared with 0x00B44320 (group-1 collision).
#include "engine/CEngineStaticMapFileBlockManager.h"

template std::_Rb_tree<long, std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock>, std::_Select1st<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> >, std::less<long>, std::allocator<std::pair<long const, CEngineStaticMapFileBlockManager::CFileBlock> > >::~_Rb_tree();
