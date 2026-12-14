// Leaf: ??0CTCCreatureFlyOnSpline@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#include "engine/CTCCreatureFlyOnSpline.h"

CTCCreatureFlyOnSpline::CTCCreatureFlyOnSpline(CThing& thing)
    : CTCBase(thing), PSpline(), EngineHandles(), Progress(0.0f),
      DeltaProgress(0.01f), Looping(false)
{
}
