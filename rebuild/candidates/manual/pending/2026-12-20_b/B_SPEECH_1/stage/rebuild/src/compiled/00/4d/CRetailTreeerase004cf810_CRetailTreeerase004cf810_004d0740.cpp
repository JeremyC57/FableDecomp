// std::_Rb_tree<unsigned long, unsigned long, _Identity<unsigned long>, less<unsigned long>, allocator<unsigned long> >::~_Rb_tree() -- STLport 4.6 destructor of the set<unsigned long> tree: clear() (inline) erases every node and re-links the header, then the base frees the header node
// Leaf: ??1?$_Rb_tree@KKU?$_Identity@K@std@@U?$less@K@2@V?$allocator@K@2@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D0740, 66 bytes, thiscall plain `ret`. One direct caller: 0x00EE9279, in 0x00EE91E0.
// Identity: CGlobal_DebugCycleThroughSpeechScript::Main 0x00EE91E0 calls it at +0x9A, where its set<unsigned long> local dies on the first
//   cancellation exit with ~set expanded; FableWin.pdb's Main destroys the same local through ??1?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@XZ. Only
//   this order of ~_Rb_tree and ~set gives retail's 613 bytes there (exchanged: 622). The set<long> pair 0x004AC140 / 0x004AC8A0 has the same order.
// Name: STLport 4.6.2 `_Rb_tree::~_Rb_tree` (`_tree.h`), the repo's STLport spelling. Was the made-up ??1CRetailTree_erase004cf810@@QAE@XZ,
//   shared with 0x004D0E20 and 0x00AE7150.
// Callees: std::_Rb_tree<unsigned long,...>::_M_erase 0x004CF810, free 0x00BFEA14 (allocator<_Node>::deallocate).
// Model: the shared stlport/fable_map.h tree and its STLport destructor (explicit instantiation), as in the landed 0x004AC140 row.
#include "stlport/fable_map.h"
template std::_Rb_tree<unsigned long, unsigned long, std::_Identity<unsigned long>, std::less<unsigned long>, std::allocator<unsigned long> >::~_Rb_tree();
