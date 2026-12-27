// CTCCrateStack::CTCCrateStack(CThing& thing) -- no crates, definition 0
// Leaf: ??0CTCCrateStack@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B6610, 66 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10.
// Class tables: 0x0126DA14, 0x01238C6C.
// Unit: the file also has 0x007B6C90, as in Fable.exe.
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CTCCRATESTACK_FILLSTACK
#define FABLE_RETAIL_VT_CTCCRATESTACK
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCCrateStack.h"

CTCCrateStack::CTCCrateStack(CThing& thing)
    : CTCBase(thing), CrateDefIndex(0)
{
}
