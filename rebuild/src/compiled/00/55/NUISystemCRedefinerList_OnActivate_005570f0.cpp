// NUISystem::CRedefinerList::OnActivate() -- on first activation set the active flag, refresh the key list and hide the attached component at its current position, then run the scrollable list's own activation
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005570F0, length 72 bytes. Vtable slot 140 of NUISystem::CRedefinerList
// (0x0124A994). Callees: BuildKeyList @ 0x00557000, the component's virtual slot 16 (+0x40, returns a C2DVector through the
// hidden pointer), CScrollableList::HideComponent(CComponent*, float, float, C2DVector, unsigned char) @ 0x00555440,
// CScrollableList::OnActivate @ 0x00556200 (tail jump).
// Layout: descriptive (no engine header): the active flag +0x17c (as OnDeactivate @ 0x00556580), the attached component
// pointer +0x18c.
// Shape: the by-value C2DVector argument is the virtual call's result built straight into its argument slot (`push 60h ;
// sub esp,8 ; push esp ; call [eax+40h]`): C2DVector has a user constructor (so it returns through the hidden pointer)
// AND a user copy constructor (without it the result lands in a frame temporary and is copied with two moves), the
// two 0.0f arguments are immediates, the component is re-read for the HideComponent call, and the base OnActivate is the
// shared tail of both paths (`jmp`).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/005570f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?OnActivate@CRedefinerList@NUISystem@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_REDEFINER_KEY_LIST_PASS33
#define FABLE_RETAIL_CSCROLLABLELIST_VISIBLELIST
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CONST_FRONT
#define FABLE_RETAIL_STLP_MAP
#include "engine/NUISystem_CUIDef.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CRedefinerList.h"

void NUISystem::CRedefinerList::OnActivate()
{
    if (!IsActivated) {
        IsActivated = true;
        BuildKeyList();
        if (PAcceptButton)
            HideComponent(PAcceptButton, 0.0f, 0.0f, PAcceptButton->GetPosition(), 0x60);
    }
    CScrollableList::OnActivate();
}
