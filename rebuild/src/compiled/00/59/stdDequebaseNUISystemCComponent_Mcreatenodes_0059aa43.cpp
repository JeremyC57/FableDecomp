// std::_Deque_base<NUISystem::CComponent*>::_M_create_nodes(T** nstart, T** nfinish) -- mallocs one 128-byte block per map slot
// Leaf: ?_M_create_nodes@?$_Deque_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXPAPAPAVCComponent@NUISystem@@0@Z
// Retail: Fable.exe @ 0x0059AA43, 33 bytes, `ret 8` (this unused). Catalog label CBasicString<char>::Fill is wrong: the
// only caller is the deque's _M_initialize_map 0x0059AC9F (`shr ebx,5`: 32 elements per block, so 4-byte elements),
// i.e. CFrontEndManager::m_stackScreens, Ego_r.pdb stack<NUISystem::CComponent*, deque<...> >. STLport: for each map
// slot, allocate(buffer_size()) through the malloc allocator (0x00BFEA0E, `push 80h`).
// Opt: size TU (loop entered by a jump to its test, `pop ecx` after the cdecl malloc).
#pragma optimize("s", on)
#include "stlport/fable_deque.h"
namespace NUISystem { class CComponent; }
template void std::_Deque_base<NUISystem::CComponent*, std::allocator<NUISystem::CComponent*> >::_M_create_nodes(NUISystem::CComponent***, NUISystem::CComponent***);
