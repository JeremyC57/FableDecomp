// CTCMultiArrow::CancelMove() -- removes this component from its parent thing
// Leaf: ?CancelMove@CTCMultiArrow@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CBEE0. Ego_r.pdb / FableWin.pdb ?CancelMove@CTCMultiArrow@@QAEXXZ.
// Callee: CThing::RemoveTC(ETCInterfaceType) @ 0x004C9840 (Ego_r + FableWin ?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z) with
//         TCI_MULTI_ARROW (136 = 0x88) on ParentThing (+0x04); `call` then `ret`, 14 bytes.
// Naming (PLAN7 Q2 class:CThing): was ?NotifyOwnerProperty136@CFlashPropertySender136@@QAEXXZ calling ?OnPropertyChanged@CBaseObject@@QAEXH@Z on local
//   models; now the PDB member on the shared headers (engine/CTCMultiArrow.h opt-in FABLE_RETAIL_CTCMULTIARROW_CANCELMOVE declares it).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCMULTIARROW_CANCELMOVE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCMultiArrow.h"

void CTCMultiArrow::CancelMove()
{
    GetParentThing().RemoveTC(TCI_MULTI_ARROW);
}
