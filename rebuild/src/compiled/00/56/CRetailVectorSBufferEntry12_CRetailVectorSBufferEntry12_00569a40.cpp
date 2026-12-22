// std::vector<std::string>::_M_clear() -- destroy the strings (each frees its buffer), then free the array
// Leaf: ?_M_clear@?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@IAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00569A40, 57 bytes, thiscall, speed mode.
// Identity: called only by std::vector<std::string>::_M_insert_overflow 0x00569E30; 12-byte element whose first word is a malloc block.
#include "stlport/fable_string.h"

template void std::vector<std::string>::_M_clear();
