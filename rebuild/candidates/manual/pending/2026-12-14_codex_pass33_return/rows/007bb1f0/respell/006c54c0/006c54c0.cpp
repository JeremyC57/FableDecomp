// Flags: /O2 /Oy /W3
// Leaf: ??0COpinionDeed@@QAE@W4EOpinionDeedType@@JABVC3DVector@@PBVCThing@@_N3J@Z
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
class CThing;
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CWORLD
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/COpinionDeed.h"

COpinionDeed::COpinionDeed(EOpinionDeedType type, long handle, const C3DVector& position,
    const CThing* target, bool happening, bool crime, long extra)
    : DeedType(type), DeedHandle(handle), Position(position), FrameHappened(CWorld::GetFrame()),
      PTarget(target), WasSearchingForWitnesses(happening), IsStillHappening(happening),
      IsCrimeReportedToVillage(false), IsCrime(crime), ExtraData(extra)
{
}
