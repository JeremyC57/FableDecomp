// Leaf: ?BuildKeyList@CRedefinerList@NUISystem@@IAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CUSERPROFILEMANAGER_RESETASSIGNEDINPUTS
#define FABLE_RETAIL_CONTROL_SCHEME_PASS32
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PASSIVEINPUTS
#include "engine/CUserProfileManager.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CKeyRedefiner.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/CASoundManager.h"

void NUISystem::CRedefinerList::BuildKeyList()
{
    ClearList();
    GenerateListItems(CUserProfileManager::Get().GetAssignedInputsPassive());
    UpdateVisibleList(0.0f, 0.2f);
    UpdateUndefinedWarning(0.2f);
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0, 0);
        PSoundManager->SetGainFader(0x80, 0, 0);
        PSoundManager->SetGainFader(0x40, 0, 0);
    }
}
