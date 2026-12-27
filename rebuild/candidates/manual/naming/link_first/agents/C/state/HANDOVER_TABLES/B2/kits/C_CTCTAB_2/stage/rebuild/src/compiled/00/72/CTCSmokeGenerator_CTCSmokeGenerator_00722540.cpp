// CTCSmokeGenerator::CTCSmokeGenerator(CThing& thing) -- no positions created yet
// Leaf: ??0CTCSmokeGenerator@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00722540, 42 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x01265D74 (retail RTTI .?AVCTCSmokeGenerator@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_VT_CTCSMOKEGENERATOR
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCSmokeGenerator.h"

CTCSmokeGenerator::CTCSmokeGenerator(CThing& thing)
    : CTCBase(thing)
    , GenerationDistance(0)
    , PositionsCreated(false)
{
}
