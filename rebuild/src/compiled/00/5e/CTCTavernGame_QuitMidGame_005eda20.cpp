// CTCTavernGame::QuitMidGame() -- the base class does nothing when a game is quit; the games override it
// Leaf: ?QuitMidGame@CTCTavernGame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005EDA20, 1 byte (`ret`).
// Identity: slot 34 of the CTCTavernGame vftable 0x012560BC (RTTI); FableWin.pdb ?QuitMidGame@CTCTavernGame@@UAEXXZ (one PDB). Retail reaches it only through the table.
// Model: the shared class of engine/CTCTavernGame.h; the row had a class of its own with a non-virtual member.
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "engine/CTCTavernGame.h"

void CTCTavernGame::QuitMidGame()
{
}
