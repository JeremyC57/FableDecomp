// CTCFireballSpell::OnRemove() -- the remove path: FinalCleanup
// Leaf: ?OnRemove@CTCFireballSpell@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C9170, thiscall, tail jump to FinalCleanup 0x007C90A0 (no ret).
// Identity (P4A_R11B4H; rulings R11b, R11d item e, F1-H2): CTCFireballSpell vftable 0x0126E964 slot 2, the CTCBase OnRemove slot (CTCBase vftable 0x0125BE0C slot 2 =
//   0x006867F0 ?OnRemove@CTCBase@@UAEXXZ, agree_pdb, the anchor); this address sits in that one slot only, and the base's body differs.
//   Ego_r.pdb and FableWin.pdb both declare a public virtual OnRemove in CTCFireballSpell; retail has no direct call to this address.
// Was: the extern "C" forwarder stand-in CTCFireballSpell_FinalCleanup -> ForwardTarget_007c90a0 (the file keeps its name, ruling NAME-R1).
// Header: engine/CTCFireballSpell.h, the guarded override FABLE_RETAIL_CTCFIREBALLSPELL_ONREMOVE (declaration only; the sibling OnKill row CTCFireballSpell_OnKill_007c9160.cpp makes the same tail call).
#define FABLE_RETAIL_CTCFIREBALLSPELL_ONREMOVE
#define FABLE_RETAIL_CTCFIREBALLSPELL_VSLOTS2
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCFIREBALLSPELL
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCFireballSpell.h"
void CTCFireballSpell::OnRemove()
{
    FinalCleanup();
}
