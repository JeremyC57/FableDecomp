// Leaf: ??1CSpellContainerList@NUISystem@@UAE@XZ
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VIRTUALS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_OFFSETS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_NEXT_SETTERS
#define FABLE_RETAIL_CSPELLCONTAINERLIST_VTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CACTION_INLINE_CTOR
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/NUISystem_CSpellContainerList.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CManager.h"
namespace NUISystem {
CSpellContainerList::~CSpellContainerList()
{
    CManager::GetInstance()->RemoveObserver(this);
    CCountedPointer<CAction> action(new CAction());
    action->ActionType = static_cast<EActionType>(0xd3);
    CManager::GetInstance()->Action(action);
}
}
// VC7.1 gives template members the state at the end of the file
#pragma optimize("s", on)
