// CTCMultiStrike::CancelMove() -- removes this component from its parent thing
// Leaf: ?CancelMove@CTCMultiStrike@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CC9B0. Ego_r.pdb / FableWin.pdb ?CancelMove@CTCMultiStrike@@QAEXXZ.
// Callee: CThing::RemoveTC(ETCInterfaceType) @ 0x004C9840 (Ego_r + FableWin ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z) with
//         TCI_MULTI_STRIKE (135 = 0x87) on ParentThing (+0x04); `call` then `ret`, 14 bytes.
// Naming (PLAN7 Q2 class:CThing): was ?Dest_val@@YIXPAUS@@@Z calling ?Dtor@Sub@@QAEXH@Z on local
//   models; now the PDB member on the shared headers (engine/CTCMultiStrike.h opt-in FABLE_RETAIL_CTCMULTISTRIKE_CANCELMOVE declares it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCMULTISTRIKE_CANCELMOVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCMultiStrike.h"

void CTCMultiStrike::CancelMove()
{
    GetParentThing().RemoveTC(TCI_MULTI_STRIKE);
}
