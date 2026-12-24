// CCombatSequenceBase::IncrementActionIndex() -- go on to the next action of the sequence
// Leaf: ?IncrementActionIndex@CCombatSequenceBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B0600, 4 bytes: `inc dword ptr [ecx+0xc] ; ret`.
// Name: Ego_r.pdb and FableWin.pdb. In Ego_r's object the function (4 bytes) stands right before IsZoneValid, as here (0x008B0610); +0xc is
//   CurrentActionIndex; the only caller is CCombatManager::SetCreatureAsAttemptedToPerformedAction 0x006EA540, on the current sequence.
//   The old name CGameScriptThing::DecrementScriptCounter came from another function with the same bytes.
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_INCREMENTACTIONINDEX
#include "engine/CCombatSequenceBase.h"

void CCombatSequenceBase::IncrementActionIndex()
{
    ++CurrentActionIndex;
}
