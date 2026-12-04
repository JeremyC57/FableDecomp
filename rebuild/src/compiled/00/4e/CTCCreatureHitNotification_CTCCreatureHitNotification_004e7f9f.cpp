// Leaf: ??0CTCCreatureHitNotification@@QAE@AAVCThing@@@Z
// Retail 004E7F9F installs the 012436CC table and initializes Flashes at +0x0C.
// VC7.1 emits the implicit scalar deleting destructor at 004EA6B2 beside it.
#pragma optimize("s",on)
#define FABLE_RETAIL_CREATURE_HIT_LIFETIME
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#define FABLE_RETAIL_CTCCREATUREHITNOTIFICATION_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "engine/EEnginePrimitiveType.h"
#include "engine/EEngineInterpolationSet.h"
#include "engine/CTCCreatureHitNotification.h"

CTCCreatureHitNotification::CTCCreatureHitNotification(CThing& thing)
    : CTCBase(thing)
{
}
