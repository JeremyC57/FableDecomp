// NUISystem::CMenuEntry::GoBackwards() -- inside a list that is not part of a list tree: cancel any key redefinition, run the
//   on-back actions and record the input time. Otherwise, with more than one list stacked: play the misc-things "back" sound, take
//   the top list out (state 0 on PC-style entries, else 6), pop it, bring the next one back (state 3), withdraw the entry's UI and
//   thing action parameters from the manager and stop observing it; then run the on-back actions and record the input time, own and
//   global.
// Leaf: ?GoBackwards@CMenuEntry@NUISystem@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0053DDD0, 524 bytes, plain `ret`. Slot 156 (+0x270) of the CMenuEntry vftable 0x0124662C.
// Callees: CRedefinerList::Cancel 0x00556470 (__fastcall static), CManager::GetInstance 0x0041E5F2 (PlaySoundW slot 40 +0xA0,
//   GetMiscThingsDef slot 42 +0xA8 by hidden pointer, RemoveThingActionParam slot 25 +0x64, RemoveUIActionParam slot 28 +0x70,
//   CObservable::RemoveObserver slot 5 +0x14 with the entry's CObserver base +4), GFGetTime 0x009E1BC0; own GetType (slot 65),
//   ChangeState(unsigned long) (slot 48, on the stacked CList), LoadAndReturnDef (slot 108, CDefPointer<const CUIDef>: PartOfListTree
//   +0x20A, PCStyle +0x221), ExecuteActions (slot 131 +0x20C) on PActionsOnBack +0x1AC; operator delete 0x00BFEA14 (pop_front).
//   Data: CList::GPreviousSelected 0x013B8A98 (through the inline accessor), CMenuEntry::GLastInputTime 0x013B8AA0.
// Names: Ego_r.pdb (release\ui_menu_entry.obj) + FableWin.pdb ?GoBackwards@CMenuEntry@NUISystem@@MAEXXZ (protected virtual);
//   GLastInputTime Ego_d.pdb only (protected static, one PDB); the misc-things def's SoundBack +0x19C (engine/NUISystem_CUIMiscThingsDef.h).
// Port (agent DEF31): was a row-local model (Component / Observer stand-ins, made-up globals LastMenuTime_013b8aa0 /
//   MenuStack_013b8a98, the on-back action call spelt SetTargetState); now the shared headers. The stacked-list block follows the
//   landed CSlider::ProcessEvent 0x0054AC90.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CREDEFINERLIST_CANCEL
#define FABLE_RETAIL_CMENUENTRY_ACTION
#define FABLE_RETAIL_CMENUENTRY_ACTIONPARAMS
#define FABLE_RETAIL_CMENUENTRY_ACTIONLISTS
#define FABLE_RETAIL_CMENUENTRY_GETACTIONS
#define FABLE_RETAIL_CMENUENTRY_GOFORWARD_BACKWARDS
#define FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME
#include "engine/CDefPointer.h"
#include "engine/GFGetTime.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/NUISystem_CRedefinerList.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/NUISystem_CMenuEntry.h"
namespace NUISystem {

void CMenuEntry::GoBackwards()
{
    if (PParent && PParent->GetType() == UI_TYPE_LIST) {
        CRedefinerList::Cancel();
        if (!PParent->LoadAndReturnDef()->PartOfListTree) {
            ExecuteActions(PActionsOnBack);
            LastInputTime = Time;
            return;
        }
    }
    if (CList::GetPreviousSelected().size() > 1) {
        CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundBack, 1);
        bool pcStyle = LoadAndReturnDef()->PCStyle;
        if (pcStyle)
            CList::GetPreviousSelected().front()->ChangeState(0);
        else
            CList::GetPreviousSelected().front()->ChangeState(6);
        CList::GetPreviousSelected().pop_front();
        CList::GetPreviousSelected().front()->ChangeState(3);
        if (PUIActionParams) {
            for (std::list<CActionParam*>::iterator it = PUIActionParams->begin(); it != PUIActionParams->end(); ++it)
                CManager::GetInstance()->RemoveUIActionParam(*it);
        }
        if (PThingActionParams) {
            for (std::list<long>::iterator it = PThingActionParams->begin(); it != PThingActionParams->end(); ++it)
                CManager::GetInstance()->RemoveThingActionParam(*it);
        }
        CManager::GetInstance()->RemoveObserver(this);
    }
    ExecuteActions(PActionsOnBack);
    LastInputTime = Time;
    GLastInputTime = GFGetTime();
}

}
