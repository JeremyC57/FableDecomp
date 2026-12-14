// NUISystem::CAction::~NUISystem::CAction() -- delete every owned element of the first list (ownership word != 1), then destroy both lists
// (second first): each frees its nodes, re-links the head to itself and frees the head.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053FD00, length 164 bytes (+ int3 padding).
// Callees: the element's virtual slot 0 (scalar deleting destructor, flag 1) and operator delete @ 0x00BFEA14
// (the nodes and the two heads).
// Shape: two head-only linked lists at +4 and +8 (node: next +0, prev +4, value +8) with inline clear/destructor
// (the head re-read through `this` on every step; nodes freed before the head is re-linked); `delete p` is the
// null test + virtual deleting destructor, with the element re-read from the node (a cached local lets VC drop
// delete's null test after the ownership read). No vtable store, so NUISystem::CAction is modelled without virtuals; the word at +0
// is unknown. No engine header and no landed relatives; local model.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/0053fd00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
