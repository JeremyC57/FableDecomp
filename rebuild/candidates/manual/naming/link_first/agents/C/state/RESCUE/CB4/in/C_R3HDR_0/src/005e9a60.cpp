// CTCTavernGame::DestroyGamePiece(CThingObject*) -- destroys a piece of the game at once: piece->Kill(true)
// Leaf: ?DestroyGamePiece@CTCTavernGame@@QAEXPAVCThingObject@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E9A60. Callee: CThing::Kill(bool) 0x004C9B80. `this` is not read.
// Name: Ego_r.pdb 0x00647490 and FableWin.pdb 0x022D1A60; in Ego_r.pdb it stands directly before NewGame 0x006474A0, as here before 0x005E9A70.
//   Landed callers: 0x007D4DE0, 0x007D5F60, 0x007D8E20, 0x008F20F0, each with a game piece.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_DESTROYGAMEPIECE
#include "engine/CTCTavernGame.h"

void CTCTavernGame::DestroyGamePiece(CThingObject* piece)
{
    ((CThing*)piece)->Kill(true);
}
