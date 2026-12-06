// PCQuitToFrontEnd() -- the PC in-game menu's quit confirmation callback: reset the world to the front end
// Leaf: ?PCQuitToFrontEnd@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047D289, 13 bytes: `mov eax,[CMainGameComponent::PMainGameComponent 0x013B86A0] ; mov ecx,[eax+24h] ;
//   jmp CWorld::ResetToFrontEnd 0x0049DCC0`.
// Identity: Ego_r.pdb 0x00489DCC + FableWin.pdb 0x01AB8917 ?PCQuitToFrontEnd@@YIXXZ; the landed CTCInGameMenu::PCSetQuitToFrontEnd 0x0047D296
//   passes it to CYesNo::SetYesCallBack (reloc_bindings.tsv binds this spelling there) and declares it the same way.
// Callees: CMainGameComponent::Get (inline: the static PMainGameComponent, ?PMainGameComponent@CMainGameComponent@@1PAV1@A, bound),
//   CMainGameComponent::GetWorld (FableWin.pdb, inline: the scoped_ptr word +0x24), CWorld::ResetToFrontEnd() 0x0049DCC0
//   (?ResetToFrontEnd@CWorld@@QAEXXZ, both PDBs; bound).
// Shape: the TU is the frame-pointer size-optimised one of its neighbour 0x0047D296 (`optimize("y", off)` + `("s", on)`); this body has no frame.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"

void __fastcall PCQuitToFrontEnd()
{
    CMainGameComponent::Get()->GetWorld().ResetToFrontEnd();
}