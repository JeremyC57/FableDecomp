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
