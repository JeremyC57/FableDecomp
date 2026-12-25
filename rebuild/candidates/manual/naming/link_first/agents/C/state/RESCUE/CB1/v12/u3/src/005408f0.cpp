// Leaf: ??1CEditBox@NUISystem@@UAE@XZ
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "engine/NUISystem_CEditBox.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CEditBox::~CEditBox()
{
    CManager::GetInstance()->RemoveObserver(this);
}
}
