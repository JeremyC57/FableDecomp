// CCombatSequence_KingScorpionTailPlunge::OnCreate() -- nothing of its own: the qualified base CCombatSequenceBase::OnCreate() (a tail jump)
// Leaf: ?OnCreate@CCombatSequence_KingScorpionTailPlunge@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00906FE0, 5 bytes (`jmp 0x008B0650`). Identity: slot 1 of the CCombatSequence_KingScorpionTailPlunge vftable;
//   Ego_r.pdb 0x0092DA50 + FableWin.pdb 0x02B40ED0 ?OnCreate@CCombatSequence_KingScorpionTailPlunge@@UAEXXZ.
// Callee: ?OnCreate@CCombatSequenceBase@@UAEXXZ 0x008B0650 (bound).
// Port + respell (agent BEH48, 2026-12-07, run uSG5): was the made-up extern "C" _CCombatSequence_KingScorpionTailPlunge_OnCreate forwarding to a made-up
//   ForwardTarget_008b0650 (in no PDB set); now the member on engine/CCombatSequence_KingScorpionTailPlunge.h (_VIRTUAL_MODEL). The ??_G row 0x008B3FB0
//   (this run) emits the class vtable, whose slot 1 this is (vtgate2).
#define FABLE_RETAIL_CCOMBATSEQUENCE_KINGSCORPIONTAILPLUNGE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "engine/CCombatSequence_KingScorpionTailPlunge.h"

void CCombatSequence_KingScorpionTailPlunge::OnCreate()
{
    CCombatSequenceBase::OnCreate();
}
