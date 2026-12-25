// CTCJackShield::CTCJackShield(CThing& thing) -- the emitter pointer empty
// Leaf: ??0CTCJackShield@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00731610, 103 bytes, `ret 4`. Name: Ego_r.pdb and FableWin.pdb.
// Class table: 0x01266EFC (retail RTTI .?AVCTCJackShield@@).
// Calls: CTCBase::CTCBase(CThing&) 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, ~CBaseIntelligentPointer 0x00A01C10.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_VT_CTCJACKSHIELD
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCJackShield.h"

CTCJackShield::CTCJackShield(CThing& thing)
    : CTCBase(thing)
{
    PEmitter = CIntelligentPointer<CThing>(0);
}
