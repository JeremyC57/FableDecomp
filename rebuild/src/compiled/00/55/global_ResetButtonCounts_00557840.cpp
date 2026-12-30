// NUISystem::CKeyRedefiner::ResetButtonCounts() -- sets the two button counters of the key page to 0
// Leaf: ?ResetButtonCounts@CKeyRedefiner@NUISystem@@SIXXZ
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00557840, 13 bytes.
#define FABLE_RETAIL_CKEYREDEFINER_RESETBUTTONCOUNTS
#include "engine/NUISystem_CKeyRedefiner.h"

void FABLE_FASTCALL NUISystem::CKeyRedefiner::ResetButtonCounts()
{
    ContextButtonCount = 0;
    QuickAccessButtonCount = 0;
}
