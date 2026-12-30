// CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Update() -- when the map is dirty, sorts the pairs by key and clears the flag
// Leaf: ?Update@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BF720. Callee: std::sort of the pair range 0x006BF6A0 (landed), which fixes the element type.
// Name: FableWin.pdb lists this instance. The older text called it CTCVillage::OnInitialActivate, a propagated label.
// Layout: the {long, CRegisteredMusicEntry} pairs are 24 bytes; vector +0x00, Compare +0x0C, Dirty +0x0D.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

template void CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Update();
