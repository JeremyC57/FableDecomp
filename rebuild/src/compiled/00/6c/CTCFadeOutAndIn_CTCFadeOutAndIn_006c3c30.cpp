// Leaf: ??0CTCFadeOutAndIn@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCFADEOUTANDIN
#define FABLE_RETAIL_CTCFADEOUTANDIN_CTOR
#define FABLE_RETAIL_CTCFADEOUTANDIN_VIRTUALS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCFadeOutAndIn.h"
CTCFadeOutAndIn::CTCFadeOutAndIn(CThing& thing)
    : CTCBase(thing)
    , FadingOut(false)
    , FadingIn(false)
    , Alpha(1.0f)
    , FramesLeftForFade(0)
{
    FadingThings.push_back(CIntelligentPointer<CThing>(&thing));
}
