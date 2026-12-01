// F570-1 syntax probe 1: FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR without FABLE_RETAIL_SUBTITLE_GETMESSAGES_PASS30 (the #ifndef arm declares the dtor)
#include "fable_string.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#include "engine/CSubtitledMessage.h"
void F570Probe1() { CSubtitledMessage m; }
