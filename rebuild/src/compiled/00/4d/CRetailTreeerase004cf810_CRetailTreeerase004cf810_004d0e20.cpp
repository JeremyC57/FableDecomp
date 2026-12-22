// std::set<unsigned long>::~set() -- STLport 4.6 container destructor (implicit): the member _Rb_tree's destructor inlined -- clear() (the out-of-line _M_erase), then free the header node
// Leaf: ??1?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@XZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D0E20, 66 bytes, thiscall plain `ret`. One direct caller: 0x00EE93D2, in 0x00EE91E0.
// Identity: CGlobal_DebugCycleThroughSpeechScript::Main 0x00EE91E0 calls it at +0x1F3, where its set<unsigned long> local dies at the normal end.
//   FableWin.pdb ??1?$set@KU?$less@K@std@@V?$allocator@K@2@@std@@QAE@XZ, called by FableWin's Main on the same local. Only this order of ~_Rb_tree
//   0x004D0740 and ~set gives retail's 613 bytes there (exchanged: 622). Was the made-up ??1CRetailTree_erase004cf810@@QAE@XZ,
//   shared with 0x004D0740 and 0x00AE7150.
// Callees: std::_Rb_tree<unsigned long,...>::_M_erase 0x004CF810, free 0x00BFEA14.
// Model: the shared stlport/fable_map.h set. The helper below is not a retail function; it makes VC7.1 emit the implicit destructor as its
//   own COMDAT, as in the landed 0x004AC8A0 row (the qualified call keeps VC7.1 from also emitting an unbound ??_G?$set copy).
#include "stlport/fable_map.h"

void DestroySetOfUnsignedLong(std::set<unsigned long>* container) { container->std::set<unsigned long>::~set(); }
