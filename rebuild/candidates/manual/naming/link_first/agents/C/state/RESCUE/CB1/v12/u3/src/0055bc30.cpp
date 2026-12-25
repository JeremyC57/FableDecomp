// Leaf: ??1CHoverable@NUISystem@@UAE@XZ
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMANAGER_GETMOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CMouseCursor.h"
#include "stlport/fable_algorithm.h"
namespace NUISystem {
CHoverable::~CHoverable()
{
    CManager::GetInstance()->RemoveObserver(this);
    std::list<CHoverable*>::iterator it = std::find(GAlreadyHovered.begin(), GAlreadyHovered.end(), this);
    if (it != GAlreadyHovered.end())
        GAlreadyHovered.erase(it);
    CMouseCursor* cursor = static_cast<CMouseCursor*>(CManager::GetInstance()->GetMouseCursor());
    if (cursor) {
        bool found = false;
        for (std::list<CHoverable*>::iterator i = GAlreadyHovered.begin(); i != GAlreadyHovered.end(); ++i) {
            CHoverable* hoverable = *i;
            if (hoverable->GetType() == 0x23 || hoverable->GetType() == 0x29)
                found = true;
        }
        if (!found)
            cursor->TurnToPointer();
    }
}
}
