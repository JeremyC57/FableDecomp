//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF481 gen): 0x004085F0 ?ResetAssignedInputs@CUserProfileManager@@QAEXXZ (was ?Populate@@YIXPAVCUserProfileManager@@@Z, MEMBER)
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00446ef0/respell/004088e0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetAssignedInputsPassive@CUserProfileManager@@QAEABV?$vector@VCActionInputControl@@V?$allocator@VCActionInputControl@@@std@@@std@@XZ
// Flags: /Gr
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RESETASSIGNEDINPUTS
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#include "engine/CUserProfileManager.h"
const std::vector<CActionInputControl>& CUserProfileManager::GetAssignedInputsPassive() {
    if(AssignedInputsPassive.empty()) ResetAssignedInputs();
    return AssignedInputsPassive;
}
