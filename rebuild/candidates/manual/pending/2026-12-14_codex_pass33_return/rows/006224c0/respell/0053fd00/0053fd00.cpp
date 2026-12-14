// Flags: /O2 /Oy /W3
// Leaf: ??1CAction@NUISystem@@QAE@XZ
// Retail ends at 0053fda2 after the return. Padding reaches 0053fdb0.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#include "engine/NUISystem_CAction.h"

namespace NUISystem {
CAction::~CAction()
{
    for (std::list<CActionParam*>::iterator it = UIActionParams.begin(); it != UIActionParams.end(); ++it) {
        if ((*it)->ActionParamType != UI_ACTION_PARAM_TYPE_COMPONENT)
            delete *it;
    }
}
}

// Retail link chooses size-optimized STLport list specializations.
#pragma optimize("s",on)
