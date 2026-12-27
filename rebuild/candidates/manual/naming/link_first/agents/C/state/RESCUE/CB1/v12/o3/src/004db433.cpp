// CTCPlot::CTCPlot(CThing&) -- the component of a thing
// Leaf: ??0CTCPlot@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB433, 24 bytes, `ret 4`, compiled for size. Class table: 0x012409B4 (RTTI .?AVCTCPlot@@).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CTCDiceGame::CTCDiceGame 0x004DB3DB. The deleting destructor is the compiler's own; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#pragma optimize("s", on)
#include "engine/CTCPlot.h"

CTCPlot::CTCPlot(CThing& thing)
    : CTCDiceGame(thing)
{
}
