// void std::__pop_heap<std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>, int>(std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<flo
// Leaf: ??$__pop_heap@PAU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@U12@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@H@std@@YIXPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@00U10@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D0B50.
// Callee: __adjust_heap 0x004D0660.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, CSubtitledMessage::CCameraTag> CTagPair;
template void __fastcall std::__pop_heap(std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>, int*);
