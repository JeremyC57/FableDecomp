// Leaf: ?OnReplace@CAIStateGroup_MinionKidGroupTag@@UAEXXZ
// Respell (agent BEH10, NAME_FIXES_QUEUE PRIORITY beh8; the T3_PORT_QUEUE own-port line of this address): was ?CAIStateGroup_MinionKidGroupTag_OnReplace@@YIXPAUCAIStateGroup_MinionKidGroupTag@@@Z,
//   a free-function stand-in; the PDB spelling (Ego_r + FableWin) at retail vftable 0x0128B35C slot 10 = 0x009340F0. The row now uses the
//   header's retail branch (FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG, Ego_r members) and the new add-only opt-in
//   FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_ONREPLACE (public virtual OnReplace).
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG
#define FABLE_RETAIL_CAISTATEGROUP_MINIONKIDGROUPTAG_ONREPLACE
#include "engine/CAIStateGroup_MinionKidGroupTag.h"
class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
void CAIStateGroup_MinionKidGroupTag::OnReplace()
{
    FrameLastPlayedIn = CWorld::GetFrame();
}
