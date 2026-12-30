// _global::_Destroy_LongWideStringPair(SLongWideString* first, SLongWideString* last) -- destroy the CWideString half of every {long, CWideString} pair in [first, last)
// Leaf: ??$_Destroy@PAU?$pair@MVCWideString@@@std@@@std@@YIXPAU?$pair@MVCWideString@@@0@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005684A0, length 34 bytes (padded to 48).
// Form: as row 0x004D0EE0 (the same template function, other types), shared headers.
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLED_MESSAGE_PASS29
#define FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#define FABLE_RETAIL_SCRIPTEDTHING_ACTION_OWNERS
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

typedef std::pair<float, CWideString> Value;
template void FABLE_FASTCALL std::_Destroy(Value*, Value*);