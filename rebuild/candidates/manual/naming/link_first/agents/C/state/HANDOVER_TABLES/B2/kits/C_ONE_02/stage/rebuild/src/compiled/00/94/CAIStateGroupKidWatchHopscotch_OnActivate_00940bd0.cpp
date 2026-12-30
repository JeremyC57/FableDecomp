// CAIStateGroup_KidWatchHopscotch::OnActivate() -- count the activation and remember its frame
// Leaf: ?OnActivate@CAIStateGroup_KidWatchHopscotch@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00940BD0. Callees: CAIStateGroupBase::PeekWorld @ 0x008FCFA0 (its result is not used: GetFrame is static), CWorld::GetFrame @ 0x0049D870.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_KidWatchHopscotch.h"

void CAIStateGroup_KidWatchHopscotch::OnActivate()
{
    ++ActivationCount;
    StartFrame = PeekWorld().GetFrame();
}
