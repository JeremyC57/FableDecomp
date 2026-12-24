// NCreatureMode::CModeJackOfBladesDeath::OnDeactivate() -- when the death mode ends, the thing is killed for good (CThing::Kill(true) 0x004C9B80).
// Leaf: ?OnDeactivate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D6890, length 11 bytes. Slot 6 of the class table 0x01267DA8, the only table that holds it.
// Name: Ego_r.pdb 00817bf0 + FableWin.pdb 0284d1a0 (behind OnActivate in both, as in retail). Was the stand-in CClass_008d6890::vfunc_6.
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
void CModeJackOfBladesDeath::OnDeactivate()
{
    ParentThing.Kill(true);
}
}
