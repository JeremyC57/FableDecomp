// Leaf: ??$__copy@PBU?$pair@MVCCameraTag@CSubtitledMessage@@@std@@PAU12@H@std@@YIPAU?$pair@MVCCameraTag@CSubtitledMessage@@@0@PBU10@0PAU10@ABUrandom_access_iterator_tag@0@PAH@Z
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING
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

typedef std::pair<float, CSubtitledMessage::CCameraTag> Value;
template Value* FABLE_FASTCALL std::__copy(const Value*, const Value*, Value*, const std::random_access_iterator_tag&, int*);