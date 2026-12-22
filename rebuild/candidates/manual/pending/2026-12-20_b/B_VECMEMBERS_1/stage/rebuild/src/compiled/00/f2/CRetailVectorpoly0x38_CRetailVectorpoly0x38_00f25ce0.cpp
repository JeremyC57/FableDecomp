// std::vector<CArenaCreatureDef>::~vector() -- destroy the elements through their virtual destructor, then free the array
// Leaf: ??1?$vector@VCArenaCreatureDef@@V?$allocator@VCArenaCreatureDef@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F25CE0, 50 bytes, thiscall, speed mode.
// Identity: called under this name by 0x00F280A0, 0x00F281E0 and 0x00F28550 (CArenaWaveDef, whose Creatures member it destroys).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArenaCreatureDef.h"

template std::vector<CArenaCreatureDef>::~vector();
