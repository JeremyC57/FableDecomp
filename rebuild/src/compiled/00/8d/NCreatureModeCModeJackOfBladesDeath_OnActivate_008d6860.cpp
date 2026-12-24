// NCreatureMode::CModeJackOfBladesDeath::OnActivate() -- remember the thing's position (CThing::GetPos 0x004C73D0, copied member by member into StartPos +0x74)
//   and clear the timer (+0x80).
// Leaf: ?OnActivate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6860, length 42 bytes. Slot 5 of the class table 0x01267DA8.
// Name: Ego_r.pdb 00817bc0 + FableWin.pdb 0284ca70. Members: Ego_r.pdb StartPos +0x74, Timer +0x80.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeJackOfBladesDeath.h"
namespace NCreatureMode {
void CModeJackOfBladesDeath::OnActivate()
{
    StartPos = ParentThing.GetPos();
    Timer = 0;
}
}
