// Leaf: ?GetSizeofClass@CCombatSequenceDef@@UAEKXZ
// HP13 (2026-11-29, RHP12-2): the class from engine/CCombatSequenceDef.h (FABLE_RETAIL_CCOMBATSEQUENCEDEF; slot 20 of vftable
//   0x01234BBC); was a row-local one-virtual model.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "engine/CCombatSequenceDef.h"
unsigned long CCombatSequenceDef::GetSizeofClass()
{
    return 104;
}
