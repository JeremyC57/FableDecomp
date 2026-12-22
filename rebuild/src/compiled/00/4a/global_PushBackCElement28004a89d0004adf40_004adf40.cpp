// std::vector<CTestQuest>::push_back(const CTestQuest&) -- copy-construct at the end when there is room (28-byte elements, copy constructor @ 0x004A89D0), else _M_insert_overflow @ 0x004ADB50
// Leaf: ?push_back@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@QAEXABVCTestQuest@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004ADF40, 59 bytes.
// Name: Ego_r.pdb and FableWin.pdb (world.obj). The caller is CWorld::LoadQuestsFromFile 0x004A0D90, which fills CWorld::ActiveTestQuests; the element is
//   the 28-byte CTestQuest, whose copy constructor and overflow member the two calls reach.
// Callees: ??0CTestQuest@@QAE@ABV0@@Z 0x004A89D0; vector<CTestQuest>::_M_insert_overflow 0x004ADB50.
// Shape: the shared STLport vector; the null test is placement new's, and the empty type tag is homed in the dead argument slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CTestQuest.h"

template void std::vector<CTestQuest>::push_back(const CTestQuest&);
