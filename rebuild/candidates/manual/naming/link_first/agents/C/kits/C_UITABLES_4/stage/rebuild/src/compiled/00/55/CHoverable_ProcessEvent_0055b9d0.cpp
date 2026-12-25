// NUISystem::CHoverable::ProcessEvent(NUISystem::EEvent) -- on a mouse movement look again whether the mouse is over the control
// Leaf: ?ProcessEvent@CHoverable@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055B9D0, 22 bytes. Slot 1 of CHoverable's CObserver table 0x0124BF90 (RTTI .?AVCHoverable@NUISystem@@), so the function
//   gets the CObserver part at +4. Name in Ego_r.pdb and FableWin.pdb.
// Callees: UpdateHovering, slot 145 (+0x244) of the first table.
// Naming (kit C_UITABLES_4): the self was ?CHoverable_ProcessEvent@@YIXPAXHH@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/NUISystem_CClickable.h"

void NUISystem::CHoverable::ProcessEvent(EEvent event)
{
    if (event == UI_EVENT_MOUSE_MOVEMENT)
        UpdateHovering();
}
