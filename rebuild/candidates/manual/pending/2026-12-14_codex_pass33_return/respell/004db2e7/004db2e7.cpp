// Leaf: ??0CTCKrakenTentacle@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: size-optimized component factory, with speed restored for pointer templates.
#pragma optimize("s", on)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#define FABLE_RETAIL_KRAKEN_TENTACLE_CTOR_PASS33
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCKrakenTentacle.h"

CTCKrakenTentacle::CTCKrakenTentacle(CThing& thing)
    : CTCBase(thing), PKraken(0), CanStrike(false), Tracking(false),
      IsStriking(false), QueuedStrikeTick(0), LastStrikeTick(0), TickToRise(0),
      DoneDeathStuff(false)
{
}
#pragma optimize("", on)
