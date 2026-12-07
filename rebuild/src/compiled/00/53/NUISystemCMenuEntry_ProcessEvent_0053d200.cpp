// NUISystem::CMenuEntry::ProcessEvent(EEvent event) -- menu-entry input: ignored for mouse movement while the mouse is disabled, while the
//   manager restores, and inside the input delay (own and global); runs the CClickable handler on PC-style entries, then LEFT / BACK go
//   backwards and RIGHT / SELECT go forward unless the entry sits in a list that is not part of a list tree while lists are stacked
// Leaf: ?ProcessEvent@CMenuEntry@NUISystem@@UAEXW4EEvent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053D200, 401 bytes + a 4-entry jump table. Slot 1 of the CObserver vftable 0x01246604 (+4): `this`
//   is the object + 4, the primary virtuals go through `lea edi,[esi-4]`.
// Callees: CManager::GetInstance 0x0041E5F2 (GetMouseDisabled slot 11 +0x2C; Restoring +0xA4 through the inline GetRestoring, FableWin),
//   GFGetTime 0x009E1BC0, CClickable::ProcessEvent 0x0055AD60, LoadAndReturnDef (slot 108 +0x1B0, CDefPointer<const CUIDef> by hidden
//   pointer; CUIDef::PCStyle +0x221, PartOfListTree +0x20A), GetType (slot 65), GoForward / GoBackwards (slots 155 / 156, +0x26C / +0x270).
//   Data: CMenuEntry::GForceProcessing 0x013B8AA8, CMenuEntry::GLastInputTime 0x013B8AA0, CList::GPreviousSelected 0x013B8A98 (empty test).
// Names: Ego_r.pdb (release\ui_menu_entry.obj 10) + FableWin.pdb; unchanged self. Was a row-local model (CComponentVirtuals with 156
//   VSlot stand-ins, made-up globals g_IgnoreInputDelay / g_LastInputTime / g_PendingList, descriptive OnSelected / OnUnselected for
//   GoBackwards / GoForward); now the shared headers (engine/NUISystem_CMenuEntry.h FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS, DEF30).
// Shape: the parent list is named once (a conditional over the type test); spelling the && chain on PParent itself re-reads it into eax
//   and copies it to ecx where retail loads ecx (two spellings tried, held/pe1 / pe2).
// Respell (agent DEF31): 0x013B8AA0 is Ego_d.pdb ?GLastInputTime@CMenuEntry@NUISystem@@1NA (protected static double; one PDB), for the
//   descriptive g_MenuTimer; one unit with GoForward 0x0053D720 and GoBackwards 0x0053DDD0 (FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME).
// Respell (agent DEF32): 0x013B8AA8 is Ego_d.pdb ?GForceProcessing@CMenuEntry@NUISystem@@1_NA (protected static bool; one PDB), for the
//   public `2_NA` the ACTION opt-in declared; one unit with its other binder CManager::Action 0x0041E6D3 (FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_CMANAGER_GETRESTORING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CMENUENTRY_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CMENUENTRY_GETACTIONS
#define FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS
#define FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME
#define FABLE_RETAIL_CMENUENTRY_GFORCEPROCESSING
#include "engine/CDefPointer.h"
#include "engine/C2DVector.h"
#include "engine/GFGetTime.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CMenuEntry.h"
namespace NUISystem {

void CMenuEntry::ProcessEvent(EEvent event)
{
    if (CManager::GetInstance()->GetMouseDisabled() && event == UI_EVENT_MOUSE_MOVEMENT)
        return;
    if (CManager::GetInstance()->GetRestoring())
        return;
    if (event != UI_EVENT_MOUSE_MOVEMENT && !GForceProcessing) {
        if (Time - LastInputTime < InputDelay)
            return;
        if (GFGetTime() - GLastInputTime < InputDelay)
            return;
    }
    if (LoadAndReturnDef()->PCStyle)
        CClickable::ProcessEvent(event);
    switch (event) {
    case UI_EVENT_LEFT:
    case UI_EVENT_BACK:
        GoBackwards();
        return;
    case UI_EVENT_RIGHT:
    case UI_EVENT_SELECT:
        {
            CList* list = PParent && PParent->GetType() == UI_TYPE_LIST ? static_cast<CList*>(PParent) : 0;
            bool stay = list && !list->LoadAndReturnDef()->PartOfListTree && !CList::GetPreviousSelected().empty();
            if (!stay)
                GoForward();
        }
        break;
    }
}

}
