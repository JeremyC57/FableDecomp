// CTCDiceGame::GetInterfaceType() const -- the interface type of the component
// Leaf: ?GetInterfaceType@CTCDiceGame@@UBE?AW4ETCInterfaceType@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB401, 6 bytes, slot 21 of the class table 0x0124093C.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CTCDiceGame.h"
#pragma optimize("s", on)

ETCInterfaceType CTCDiceGame::GetInterfaceType() const
{
    return TCI_DICE_GAME;
}
