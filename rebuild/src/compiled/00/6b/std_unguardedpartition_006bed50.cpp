// std::__unguarded_partition(pair<long, CMusicManager::CRegisteredMusicEntry>* first, pair<..>* last, pair<..> pivot, CKeyPairCompareLess comp) -- STLport quicksort partition of the registered-music map by ID; returns the split point
// Leaf: ??$__unguarded_partition@PAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@U12@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@std@@YIPAU?$pair@JVCRegisteredMusicEntry@CMusicManager@@@0@PAU10@0U10@V?$CKeyPairCompareLess@JVCRegisteredMusicEntry@CMusicManager@@@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BED50, 89 bytes, `ret 1Ch`.
// Callers: the CMusicManager registered-music __introsort_loop.
// Callees: std::swap of the pair @ 0x006BE870 (out of line, `__fastcall`; iter_swap is expanded and calls it), CWideString::~CWideString() @ 0x0099B510
//   (the by-value pivot's two strings).
// Types (Ego_r.pdb): pair<long, CMusicManager::CRegisteredMusicEntry> (24 bytes: key +0, SrcFileName +4, DstFileName +8,
//   Gain +0xC, Offset +0x10, CacheToHD +0x14) and the empty CKeyPairCompareLess<long, CRegisteredMusicEntry> (signed).
// Shape: STLport 4.x `__unguarded_partition(first, last, _Tp pivot, comp)` from a /Gr TU (`__fastcall`: first in ecx,
//   last in edx, the 24-byte pivot and the comparator slot on the stack, `ret 1Ch`): `for (;;) { while (comp(*first,
//   pivot)) ++first; --last; while (comp(pivot, *last)) --last; if (!(first < last)) return first; iter_swap(first,
//   last); ++first; }` -- the pivot key reloaded at the loop head after the swap call; the pivot's strings destroyed on
//   the way out (DstFileName first). Same source as the CFaction twin 0x006BA100.
// Label correction: the catalog `Heap_PartitionScriptInfo` is descriptive.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CMusicManager.h"

typedef std::pair<long, CMusicManager::CRegisteredMusicEntry> CMusicEntryPair;
template std::pair<long, CMusicManager::CRegisteredMusicEntry>* __fastcall std::__unguarded_partition(std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>*, std::pair<long, CMusicManager::CRegisteredMusicEntry>, CKeyPairCompareLess<long, CMusicManager::CRegisteredMusicEntry>);
