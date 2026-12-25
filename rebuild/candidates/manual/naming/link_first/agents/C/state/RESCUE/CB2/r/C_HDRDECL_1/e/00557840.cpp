// NUISystem::CKeyRedefiner::ResetButtonCounts() -- clears the two counters from which GetSubTypeForAction 0x00557CA0 numbers the buttons
// Leaf: ?ResetButtonCounts@CKeyRedefiner@NUISystem@@SIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00557840. Caller: CRedefinerList::ClearList 0x005567B0.
// Names: Ego_r.pdb and FableWin.pdb. ContextButtonCount 0x013B8ACC, QuickAccessButtonCount 0x013B8AD0.
#include "fable_compiler.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CKEYREDEFINER_BUTTONCOUNTS
#include "fable_string.h"
#include "engine/NUISystem_CKeyRedefiner.h"

void FABLE_FASTCALL NUISystem::CKeyRedefiner::ResetButtonCounts()
{
    ContextButtonCount = 0;
    QuickAccessButtonCount = 0;
}
