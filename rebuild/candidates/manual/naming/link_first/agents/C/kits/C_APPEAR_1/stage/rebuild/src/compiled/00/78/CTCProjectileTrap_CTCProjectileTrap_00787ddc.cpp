// CTCProjectileTrap::CTCProjectileTrap(CThing& thing) -- both timers off, no shots this round, no target
// Leaf: ??0CTCProjectileTrap@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00787DDC, 54 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCTrapBase::CTCTrapBase 0x0078918D, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Class tables: 0x0126B90C; CIntelligentPointer<CThing> 0x01238C6C.
// Compiled for size. The end of the file is not: the deleting destructor of CIntelligentPointer<CThing> beside its class table is a speed copy, as 0x004A9710 is.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCProjectileTrap.h"

#pragma optimize("s", on)
CTCProjectileTrap::CTCProjectileTrap(CThing& thing)
    : CTCTrapBase(thing), ShotTimer(-1), IdleTimer(-1), NumShotsThisRound(0)
{
}
#pragma optimize("", on)
