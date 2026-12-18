// CTCHealLife::CancelMove() -- removes this component from its parent thing
// Leaf: ?CancelMove@CTCHealLife@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C3E90. Ego_r.pdb / FableWin.pdb ?CancelMove@CTCHealLife@@QAEXXZ.
// Callee: CThing::RemoveTC(ETCInterfaceType) @ 0x004C9840 (Ego_r + FableWin ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z) with
//         TCI_HEAL_LIFE (153 = 0x99) on ParentThing (+0x04); `call` then `ret`, 14 bytes.
// Naming (PLAN7 Q2 class:CThing): was ?Dest_val@@YIXPAUS@@@Z calling ?Dtor@Sub@@QAEXH@Z on local
//   models; now the PDB member on the shared headers (engine/CTCHealLife.h opt-in FABLE_RETAIL_CTCHEALLIFE_CANCELMOVE declares it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCHEALLIFE_CANCELMOVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCHealLife.h"

void CTCHealLife::CancelMove()
{
    GetParentThing().RemoveTC(TCI_HEAL_LIFE);
}
