// CTCKrakenTentacle::RemoveObstruction() -- kill the obstruction thing if it is still alive, clear PObstruction and reset QueuedStrikeTick
// Leaf: ?RemoveObstruction@CTCKrakenTentacle@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F0810, length 120 bytes. Callers 0x007F089A, 0x007F13A7, 0x007F1584 (CTCKrakenTentacle)
// and 0x008CF5CA (CCreatureAction_TentacleStrikeInto::Initialise).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (x4), CThing::Kill(bool) @ 0x004C9B80, CBaseIntelligentPointer ctor
// @ 0x00A01B10 / SetPItem @ 0x00A01B90 (x2) / dtor @ 0x00A01C10; CIntelligentPointer<CThing> vtable 0x01238C6C.
// Layout: PDB CTCKrakenTentacle (0x50) matches retail here: PObstruction +0x18, QueuedStrikeTick +0x2C.
// Shape: IS_THING_ALIVE is expanded round Kill(true) only; the assignment of 0 (a temporary CIntelligentPointer<CThing>) and the
//   reset of the tick are unconditional.
// The class and its members come from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CTCKRAKENTENTACLE_TRACK_PASS26
#define FABLE_RETAIL_CTCKRAKENTENTACLE_REMOVEOBSTRUCTION
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/ThingAlive.h"
#include "engine/CTCKrakenTentacle.h"

void CTCKrakenTentacle::RemoveObstruction()
{
    if (IS_THING_ALIVE(PObstruction))
        PObstruction->Kill(true);
    PObstruction = 0;
    QueuedStrikeTick = 0;
}
