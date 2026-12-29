// void std::__unguarded_linear_insert<std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>>(std::pair<float, CSubtitledMessage::CCameraTag> *, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyP
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@U12@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@std@@YIXPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@U10@V?$CKeyPairCompareLess@MVCCameraTag@CSubtitledMessage@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CFD40.
// Caller: __linear_insert 0x004D1000. No callees.
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, CSubtitledMessage::CCameraTag> CTagPair;
template void __fastcall std::__unguarded_linear_insert(std::pair<float, CSubtitledMessage::CCameraTag>*, std::pair<float, CSubtitledMessage::CCameraTag>, CKeyPairCompareLess<float, CSubtitledMessage::CCameraTag>);
