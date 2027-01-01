// CancelUndoStat() -- the stat-undo yes/no dialog's cancel callback: the dialog and the mouse pointer stop being concurrent exclusive observers of
// the UI manager, the pointer goes back to observing mouse movement, and the dialog's yes / no buttons are released too
// Leaf: ?CancelUndoStat@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0056E974, 215 bytes, free __fastcall (no arguments), plain `ret`, /Os (`pop esi; ret`).
// Name: Ego_r.pdb / FableWin.pdb ?CancelUndoStat@@YIXXZ. Same TU and the same bytes (relocations aside) as the landed sibling
//   ?CancelUndoAbility@@YIXXZ 0x0056E866 (the undo-ability dialog's cancel callback), which models the classes row-locally; this row uses the shared headers.
// Callees: ?GetInstance@CManager@NUISystem@@SIPAV12@XZ 0x0041E5F2 (x5); CObservable virtuals RemoveConcurrentExclusiveObserver (slot 10, +0x28) and
//   AddObserver (slot 2, +0x08) (engine/NUISystem_CObservable.h), each CComponent argument converted to its CObserver base (+4, null-preserving);
//   CObserver::ObserveEvent (slot 3 of the +4 vtable) with UI_EVENT_MOUSE_MOVEMENT = 25; CComponent::FindChild(CCharString) (slot 3, +0x0C; the
//   CCharString argument built in place by ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0).
// Globals: ?pyes_no@@3PAVCComponent@NUISystem@@A 0x013B8B04 and ?pmouse@@3PAVCComponent@NUISystem@@A 0x013B8B00 (the spellings the
//   table binds with witness 0x0056E866). Strings: "PC_YESNO_GAME_YESBUTTON" 0x01236734, "PC_YESNO_GAME_NOBUTTON" 0x0123671C.
// Names (C_ONE_12D): 0x013B8AFC StatToUndo, 0x013B8B00 pmouse, 0x013B8B04 pyes_no, 0x013B8B08 AbilToUndo are variables of tc_inventory_experience.obj
//   in Ego_r, Ego_d and FableWin; the PDBs record pmouse and pyes_no as file-local. Here they are external: the users are files of their own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CYESNO
#include "fable_string.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CObservable.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CYesNo.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2)
extern NUISystem::CComponent* pyes_no;
extern NUISystem::CComponent* pmouse;

void __fastcall CancelUndoStat()
{
    NUISystem::CManager::GetInstance()->RemoveConcurrentExclusiveObserver(pyes_no);
    NUISystem::CManager::GetInstance()->RemoveConcurrentExclusiveObserver(pmouse);
    NUISystem::CManager::GetInstance()->AddObserver(pmouse);
    pmouse->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    NUISystem::CComponent* yes_button = pyes_no->FindChild(CCharString("PC_YESNO_GAME_YESBUTTON"));
    if (yes_button)
        NUISystem::CManager::GetInstance()->RemoveConcurrentExclusiveObserver(yes_button);
    NUISystem::CComponent* no_button = pyes_no->FindChild(CCharString("PC_YESNO_GAME_NOBUTTON"));
    if (no_button)
        NUISystem::CManager::GetInstance()->RemoveConcurrentExclusiveObserver(no_button);
}