// void std::__push_heap<std::pair<long, CMusicManager::CRegisteredMusicEntry> *, int, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>>(std::pair<long, CMusicManager::CRegisteredMusicEntry> *, int, int, std::pair<long, CMusicManager
// Leaf: ??$__push_heap@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@HU12@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIXPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@HHU10@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// Flags: /Gr
// Retail: Fable.exe @ 0x006BE9D0, 208 bytes.
// 0x0099B7D0, CWideString::~CWideString 0x0099B510.
// Shape: STLport `__push_heap` (`hole > top` test, rotated loop) over a 24-byte element
// (`lea eax,[ebx+ebx*2]` * 8): long key +0, CMusicManager::CRegisteredMusicEntry +4 (Ego_r.pdb, 20
// bytes: CWideString SrcFileName, DstFileName, float Gain, Offset, bool CacheToHD).
// The implicit pair/entry operator= is the key move, two out-of-line CWideString assignments, then
// Gain/Offset as dword moves and the bool as a byte move; the key test is SIGNED (`jge`). The
// by-value argument's strings are destroyed in reverse order at the end.
// /Gr: first=ecx, hole=edx; `ret 20h` = top + 24-byte pair + the empty comparator.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> CMusicEntryPair;
template void __fastcall std::__push_heap(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, int, int, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>);
