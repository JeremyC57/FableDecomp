// CTCDiceGame::CTCDiceGame(CThing&) -- the component of a thing: no players, no current player
// Leaf: ??0CTCDiceGame@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB3DB, 38 bytes, `ret 4`, compiled for size. Class table: 0x0124093C (RTTI .?AVCTCDiceGame@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCBase::CTCBase 0x00686800. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE   // called: 0x004A96F0
#include "engine/CTCDiceGame.h"
#pragma optimize("s", on)

CTCDiceGame::CTCDiceGame(CThing& thing)
    : CTCBase(thing)
    , NumberOfPlayers(0)
    , CurrentPlayer(0)
{
}

namespace {   // Fidelity: scaffolding, not retail (never called): a second use of the destructor, as in the unit of Fable.exe, keeps VC7.1 from expanding it in the deleting destructor
void DestroyDiceGame(CTCDiceGame* game) { game->CTCDiceGame::~CTCDiceGame(); }
}
