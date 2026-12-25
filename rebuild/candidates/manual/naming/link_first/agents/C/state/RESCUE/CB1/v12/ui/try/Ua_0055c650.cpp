// Leaf: ??0CMouseCursor@NUISystem@@QAE@J@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CMANAGER_MOUSECURSOR
#define FABLE_RETAIL_CMOUSECURSOR_OVERRIDES
#include "engine/NUISystem_CMouseCursor.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CMouseCursor::CMouseCursor(long def)
    : CSprite(def)
{
    CManager::GetInstance()->AddObserver(this);
    ObserveEvent(static_cast<EEvent>(0x19));
    CManager::GetInstance()->SetMouseCursor(this);
}

CMouseCursor::~CMouseCursor()
{
    CManager::GetInstance()->RemoveObserver(this);
    CManager::GetInstance()->SetMouseCursor(0);
}
}
