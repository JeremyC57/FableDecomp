// NBalverineCombat::SetLungedThisFrame() -- remembers the current world frame as the frame of the last balverine lunge
// Leaf: ?SetLungedThisFrame@NBalverineCombat@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009054F0, 11 bytes, __fastcall without arguments.
// Name: Ego_r.pdb and FableWin.pdb. LungeLastFrameUsed 0x013BB660: ?LungeLastFrameUsed@NBalverineCombat@@3JA is a public symbol of the three PDBs;
//   CanLungeThisFrame 0x00905550 reads it.
// Callee: CWorld::GetFrame 0x0049D870. Caller: CCreatureAction_BalverineLungeAttack::Initialise 0x008CC8E0.
#define FABLE_RETAIL_CWORLD
#include "engine/CWorld.h"

namespace NBalverineCombat {
extern long LungeLastFrameUsed;                      // 0x013BB660
void FABLE_FASTCALL SetLungedThisFrame()
{
    LungeLastFrameUsed = CWorld::GetFrame();
}
}
