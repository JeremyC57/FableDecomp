// CAnimateThing::ClearCombinationAnims() -- clears the combination animations of the current and of the delayed animation
// Leaf: ?ClearCombinationAnims@CAnimateThing@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070D510, thiscall, tail jump into the second clear; called by CModeScorpionKingVulnerable::Recover 0x008DF3A0.
// Identity: Ego_r.pdb and FableWin.pdb list the public member void ClearCombinationAnims(). The two lists are CurrentAnim.CombinationAnims (+0x58) and
//   DelayedAnim.CombinationAnims (+0x64). The next function 0x0070D530 clears CurrentAnim.TransitionAnimSets (+0x54): ClearTransitionAnims, which
//   follows this one in FableWin.pdb too (0x01E966F0, 0x01E96720).
// Callee: std::_List_base<CAnimSet>::clear 0x0070B8A0 (twice).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CANIMATETHING_CLEARCOMBINATIONANIMS
#include "stlport/fable_containers.h"
#include "engine/CAnimateThing.h"

void CAnimateThing::ClearCombinationAnims()
{
    CurrentAnim.CombinationAnims.clear();
    DelayedAnim.CombinationAnims.clear();
}
