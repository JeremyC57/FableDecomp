// Leaf: ?GetPOwnerObject@CAIStateGroup_MinionSitOnSeat@@MAE_NPAPAVCThing@@@Z
// Respell + port (agent BEH11, from agent BEH10's held respell; NAME_FIXES_QUEUE PRIORITY beh8; T3 nf324 own-port line of this address): was
//   ?CAIStateGroup_MinionSitOnSeat_GetPOwnerObject@@YI_NPAVCAIStateGroup_MinionSitOnSeat@@PAXPAPAVCThing@@@Z, a free-function stand-in on a
//   row-local non-polymorphic class; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128CFBC slot 16 = 0x00902134. R522-7: the method is
//   virtual, so the row takes the class from engine/CAIStateGroup_MinionSitOnSeat.h's landed _VIRTUAL_MODEL branch (which already declares slot 16
//   protected virtual; the macro set of the landed 0x0090F690 Initialise) instead of a local class. Body unchanged (`*out = 0`, true, `ret 4`; /Os as HEAD).
#pragma optimize("s",on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEAT_VIRTUAL_MODEL
#include "engine/CAIStateGroup_MinionSitOnSeat.h"

bool CAIStateGroup_MinionSitOnSeat::GetPOwnerObject(CThing** out)
{
    *out = 0;
    return true;
}
