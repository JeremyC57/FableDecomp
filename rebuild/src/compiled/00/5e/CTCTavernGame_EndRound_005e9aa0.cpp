// CTCTavernGame::EndRound() -- the round is over: the game is not in session any more
// Leaf: ?EndRound@CTCTavernGame@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9AA0, 5 bytes, thiscall; slot 33 of the class table 0x012560BC.
// Name: Ego_r.pdb and FableWin.pdb. Was a method of a class named after the address.
#define FABLE_RETAIL_CTCTAVERNGAME
#include "engine/CTCTavernGame.h"

void CTCTavernGame::EndRound()
{
    GameInSession = false;
}
