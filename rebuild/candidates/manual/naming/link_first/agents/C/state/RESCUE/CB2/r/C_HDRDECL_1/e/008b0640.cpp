// CCombatSequenceBase::Stop() -- the sequence no longer runs and starts again at its first action; the class hears OnStop (slot 18)
// Leaf: ?Stop@CCombatSequenceBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B0640.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_STOP
#include "engine/CCombatSequenceBase.h"

void CCombatSequenceBase::Stop()
{
    Running = false;
    CurrentActionIndex = 0;
    OnStop();
}
