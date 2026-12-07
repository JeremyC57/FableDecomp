// NUISystem::CMenuEntry::GoForward() -- unless the entry is heading for state 2: hand its UI and thing action parameters to the
//   manager; when available, run the pre-actions, put every child into state 5 (noting a child list), play the misc-things sound
//   unless a child list, pre-actions or actions exist, then run the actions; otherwise just play the sound. Record the input time, and
//   the global one unless the entry sits in a list that is not part of a list tree.
// Leaf: ?GoForward@CMenuEntry@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053D720, 585 bytes, plain `ret`. Slot 155 (+0x26C) of the CMenuEntry vftable 0x0124662C.
// Callees: CManager::GetInstance 0x0041E5F2 (AddThingActionParam slot 24 +0x60, AddUIActionParam slot 27 +0x6C, PlaySoundW slot 40
//   +0xA0, GetMiscThingsDef slot 42 +0xA8 by hidden pointer), GFGetTime 0x009E1BC0; own ExecuteActions (slot 131 +0x20C) on PPreActions
//   +0x1B0 / PActions +0x1A4; the children's GetType (slot 65) and ChangeState(unsigned long) (slot 48); the parent's LoadAndReturnDef
//   (slot 108, CDefPointer<const CUIDef>: PartOfListTree +0x20A; retail's flag word at the frame bottom is the conditional temporary).
//   The sound is the misc-things def's +0x1A4, SoundError by engine/NUISystem_CUIMiscThingsDef.h (static asserts from Transfer 0x00430900).
//   Data: CMenuEntry::GLastInputTime 0x013B8AA0.
// Names: Ego_r.pdb (release\ui_menu_entry.obj) + FableWin.pdb ?GoForward@CMenuEntry@NUISystem@@MAEXXZ (protected virtual);
//   GLastInputTime Ego_d.pdb only (protected static, one PDB).
// Port (agent DEF31): was a row-local model (CManager / CComponent / CMenuEntry stand-ins, a CRefCounted def base, descriptive
//   UseUIActionParam / UseThingActionParam / KeepTimer / ForwardSound and the global g_MenuTimer); now the shared headers. The parent
//   list is named once through a conditional over the type test, as the landed ProcessEvent 0x0053D200.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMENUENTRY_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CMENUENTRY_GETACTIONS
#define FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS
#define FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME
#include "engine/CDefPointer.h"
#include "engine/GFGetTime.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/NUISystem_CMenuEntry.h"
namespace NUISystem {

void CMenuEntry::GoForward()
{
    if (TargetState == 2)
        return;
    if (PUIActionParams) {
        for (std::list<CActionParam*>::iterator it = PUIActionParams->begin(); it != PUIActionParams->end(); ++it)
            CManager::GetInstance()->AddUIActionParam(*it);
    }
    if (PThingActionParams) {
        for (std::list<long>::iterator it = PThingActionParams->begin(); it != PThingActionParams->end(); ++it)
            CManager::GetInstance()->AddThingActionParam(*it);
    }
    if (IsAvailable) {
        ExecuteActions(PPreActions);
        bool hasList = false;
        for (unsigned long i = 0; i < Children.size(); ++i) {
            if (Children[i]->GetType() == UI_TYPE_LIST)
                hasList = true;
            Children[i]->ChangeState(5);
        }
        if (!hasList && !PPreActions && !PActions)
            CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundError, 1);
        ExecuteActions(PActions);
    } else {
        CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundError, 1);
    }
    LastInputTime = Time;
    CComponent* list = PParent && PParent->GetType() == UI_TYPE_LIST ? PParent : 0;
    if (!list || list->LoadAndReturnDef()->PartOfListTree)
        GLastInputTime = GFGetTime();
}

}
