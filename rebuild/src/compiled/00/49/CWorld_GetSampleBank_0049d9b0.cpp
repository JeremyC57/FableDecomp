// CWorld::GetSampleBank() const: the sample bank of the main game component
// Leaf: ?GetSampleBank@CWorld@@QBEAAVCASoundBank@@XZ
#define FABLE_RETAIL_CWORLD_GETSAMPLEBANK
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
CASoundBank& CWorld::GetSampleBank() const
{
    return Component->GetSampleBank();
}
