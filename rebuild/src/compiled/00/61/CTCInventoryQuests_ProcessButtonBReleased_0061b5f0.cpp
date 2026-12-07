// CTCInventoryQuests::ProcessButtonBReleased() -- B on the quests screen: leaves test-quest mode first (DeactivateSelectedTestQuest),
//   then the base inventory's B handling (NInventory::CTCInventoryBase::ProcessButtonBReleased, qualified, as the tail jump)
// Leaf: ?ProcessButtonBReleased@CTCInventoryQuests@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0061B5F0, 26 bytes (+6 int3). Slot 59 of CTCInventoryQuests' vtable 0x012585B4.
// Shape: `push esi ; mov esi,ecx ; mov al,[esi+157h] ; test al,al ; je ; call 0x0061AC60 ; mov ecx,esi ; pop esi ; jmp 0x005BC66F`.
// Port (agent DEF39, 2026-12-07, F38-2): onto engine/CTCInventoryQuests.h (ActiveTestQuestMode +0x157 from the QUESTLIST member list;
//   add-only FABLE_RETAIL_CTCINVENTORYQUESTS_PROCESSBUTTONBRELEASED declares the override and DeactivateSelectedTestQuest) and
//   engine/NInventory_CTCInventoryBase.h (_VTABLE: the base slot 59). Was the free __fastcall stand-in
//   ?CTCInventoryQuests_ProcessButtonBReleased@@YIXPAVCTCInventoryQuests@@@Z over a row-local struct, whose tail bound the made-up
//   ?CTCInventoryQuests_HelperB@@YIXPAVCTCInventoryQuests@@@Z to 0x005BC66F. Names: Ego_r.pdb + FableWin.pdb
//   ?ProcessButtonBReleased@CTCInventoryQuests@@UAEXXZ, ?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ,
//   ?DeactivateSelectedTestQuest@CTCInventoryQuests@@QAEXXZ.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_CTCINVENTORYQUESTS_PROCESSBUTTONBRELEASED
#include "engine/CTCInventoryQuests.h"

void CTCInventoryQuests::ProcessButtonBReleased()
{
    if (ActiveTestQuestMode)
        DeactivateSelectedTestQuest();
    NInventory::CTCInventoryBase::ProcessButtonBReleased();
}
