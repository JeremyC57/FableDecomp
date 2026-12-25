// NUISystem::CHoverable::~CHoverable() -- stop observing the front-end manager, drop this hoverable from the global hoverable list, and when the manager
//   has a hover cursor and no remaining hoverable is of type 0x23 or 0x29, tell the cursor (virtual slot 151); then the CChangingStateComponent base
//   destructor.
// Leaf: ??1CHoverable@NUISystem@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055BC30, 203 bytes; ends in a tail jump to the base destructor.
// Callees: NUISystem::CManager::GetInstance @ 0x0041E5F2 (`__fastcall`, no arguments; called twice), the manager's virtual slot 5 (+0x14, takes the
//   observer subobject at this+4), free @ 0x00BFEA14 (the erased list node), each hoverable's virtual slot 65 (+0x104, the component type), the manager
//   member at +0xb8's virtual slot 151 (+0x25c), NUISystem::CChangingStateComponent::~CChangingStateComponent @ 0x0052CCF0.
// Globals: the static list<CHoverable*> of live hoverables @ 0x013B8AD4 (sentinel pointer, 12-byte nodes; its dynamic initialiser 0x0121A6D0 is landed).
// Vtables: NUISystem::CHoverable 0x0124BFB4 (+0), 0x0124BF90 (+4), 0x0124BF88 (+0x18) (rtti-vtables.tsv).
// Shape: `remove` written as an inline find then `if (it != end) erase(it)` (the redundant `cmp eax,ecx` after the hit); the scan for a remaining
//   type-0x23/0x29 hoverable is a bool in bl re-reading the list sentinel each pass (the virtual calls may change it); the cursor pointer is a named local
//   (the `push ecx` frame word); no ctor in the TU so only `??1` is emitted.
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
