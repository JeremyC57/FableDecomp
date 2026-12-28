// CVectorMap<long, CMusicManager::CRegisteredMusicEntry >::Update() -- sorts the pairs by key if something was put in since the last time (Dirty)
// Leaf: ?Update@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF720, 32 bytes, thiscall.
// Name: FableWin.pdb and Ego_d.pdb. Its one callee is std::sort of these pairs 0x006BF6A0; CMusicManager::RegisterMusic 0x006BE080 sorts its map with it.
// Callees: sort 0x006BF6A0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "engine/CMusicManager.h"
#include "engine/CVectorMap.h"
template void CVectorMap<long, CMusicManager::CRegisteredMusicEntry, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry > >::Update();
