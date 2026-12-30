// CCombatSequenceBase::Stop() -- not running any more, back to the first action, then OnStop
// Leaf: ?Stop@CCombatSequenceBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B0640.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_STOP_ONE
#include "stlport/fable_containers.h"
#include "engine/CCombatSequenceBase.h"

void CCombatSequenceBase::Stop()
{
    Running = false;
    CurrentActionIndex = 0;
    OnStop();
}
