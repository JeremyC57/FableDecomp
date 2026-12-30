// _global::_Push_heap(SPair*, long, long, SPair, SLess) -- heap sift-up for 8-byte (float key, EConversationAttitude) pairs
// Leaf: ??$__push_heap@PAU?$pair@MW4EConversationAttitude@@@std@@HU12@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@std@@YIXPAU?$pair@MW4EConversationAttitude@@@0@HHU10@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CFD80, 86 bytes, `ret 0x10`.  No callees.
// Called by the landed _Adjust_heap @ 0x004D04F0 (same instantiation; its model is reused here).
// Element: std::pair<float, EConversationAttitude> (8 bytes); CKeyPairCompareLess<float,
// EConversationAttitude> is `a.first < b.first` (`fld [parent] ; fcomp [value] ; test ah,5 ; jp`).
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the pair by value and
// the empty comparator (4 + 8 + 4 = 0x10).  Moves are two dword copies through eax.
// Shape: SGI/STLport `__push_heap` (`parent = (hole - 1) / 2; while (hole > top && comp(first[parent], value))`).
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CGlobalDef.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"
typedef std::pair<float, EConversationAttitude> TAttitudePair;
template void __fastcall std::__push_heap(TAttitudePair*, int, int, TAttitudePair, CKeyPairCompareLess<float, EConversationAttitude>);
