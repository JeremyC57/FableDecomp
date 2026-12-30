// void std::__adjust_heap<std::pair<float, EConversationAttitude> *, int, std::pair<float, EConversationAttitude>, CKeyPairCompareLess<float, EConversationAttitude>>(std::pair<float, EConversationAttitude> *, int, int, std::pair<float, EConversationAttitude>, CKeyPairCompareLess<float, EConversationAt
// Leaf: ??$__adjust_heap@PAU?$pair@MW4EConversationAttitude@@@std@@HU12@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@std@@YIXPAU?$pair@MW4EConversationAttitude@@@0@HHU10@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D04F0, 111 bytes.
// Callee: 0x004CFD80 _Push_heap (same instantiation).  Link-time __fastcall: first in ecx, hole in
// edx, then bottom, the pair by value (8 bytes, built in its slot by the user copy constructor)
// and the empty CKeyPairCompareLess<float,EConversationAttitude> (4-byte slot); `ret 0x10`.
// Shape: VC7.1 <algorithm> `_Adjust_heap`; the key compare is `fld [idx] ; fcomp [idx-1] ;
// test ah,5 ; jp` = `first[idx].first < first[idx-1].first` on floats.  The bottom case reuses
// idx (`first[hole] = first[idx - 1]`), as in the sibling int-key rows 0x00680750/0x004CBED0.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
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
template void __fastcall std::__adjust_heap(std::pair<float, EConversationAttitude>*, int, int, std::pair<float, EConversationAttitude>, CKeyPairCompareLess<float, EConversationAttitude>);
