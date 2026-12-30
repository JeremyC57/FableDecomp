// CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Insert(key, value) -- appends the pair and marks the map unsorted
// Leaf: ?Insert@?$CVectorMap@JVCRegisteredMusicEntry@CMusicManager@@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@@QAEXABJABVCRegisteredMusicEntry@CMusicManager@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006BF500, 107 bytes (`ret 8`). No direct caller: RegisterMusic 0x006BE080 holds the body expanded.
// Callees: the CWideString copy constructor 0x0099B720 (twice), vector<pair<long, CRegisteredMusicEntry> >::push_back 0x006BF410 (landed; it
//   fixes the element type), ~CWideString 0x0099B510 (twice).
// Name: FableWin.pdb lists this instance. The older text named the map by its address; the catalog label CTCSkeletalMorph::AddSkeletalMorph is propagated.
// Layout: the {long, CRegisteredMusicEntry} pairs are 24 bytes; vector +0x00, Compare +0x0C, Dirty +0x0D.
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

template void CVectorMap<long, CMusicManager::CRegisteredMusicEntry>::Insert(const long&, const CMusicManager::CRegisteredMusicEntry&);
