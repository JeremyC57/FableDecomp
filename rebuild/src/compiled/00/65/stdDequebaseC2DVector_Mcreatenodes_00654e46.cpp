// std::_Deque_base<pair<CCharString, long> >::_M_create_nodes(T** nstart, T** nfinish) -- mallocs one 128-byte block per map slot
// Leaf: ?_M_create_nodes@?$_Deque_base@U?$pair@VCCharString@@J@std@@V?$allocator@U?$pair@VCCharString@@J@std@@@2@@std@@IAEXPAPAU?$pair@VCCharString@@J@2@0@Z
// Retail: Fable.exe @ 0x00654E46, 33 bytes, `ret 8` (this unused). Catalog label CBasicString<char>::Fill is wrong: the
// only caller is a deque _M_initialize_map 0x00655516 (`shr ebx,4`: 16 elements per block, so 8-byte elements),
// called only by the constructor 0x00655C55 of deque<pair<CCharString, long> >.
// STLport: for each map slot, allocate(buffer_size()) through the malloc allocator (0x00BFEA0E, `push 80h`).
// Opt: size TU (loop entered by a jump to its test, `pop ecx` after the cdecl malloc).
#pragma optimize("s", on)
#include "rebuild_abi.h"
#include "fable_string.h"
#include "stlport/fable_deque.h"
typedef std::pair<CCharString, long> CMessage;
template void std::_Deque_base<CMessage, std::allocator<CMessage> >::_M_create_nodes(CMessage**, CMessage**);
