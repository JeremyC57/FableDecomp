// CCombatSequence_VillagerComboUnblockable::GetName() const -- the sequence name "COMBAT_SEQUENCE_VILLAGER_COMBO_ATTACK_UNBLOCKABLE", returned by value
// Leaf: ?GetName@CCombatSequence_VillagerComboUnblockable@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B4820, thiscall, hidden return pointer. Identity: slot 2 of vftable of CCombatSequence_VillagerComboUnblockable;
//   Ego_r.pdb 0x008ECE90 + FableWin.pdb 0x02A34ED0 ?GetName@CCombatSequence_VillagerComboUnblockable@@UBE?AVCCharString@@XZ.
// Callee: ??0CCharString@@QAE@PBDJ@Z 0x0099EBF0 (bound).
// Port + respell (agent BEH48, 2026-12-07, run uSG5): was the made-up extern "C" __fastcall @CCombatSequence_VillagerComboUnblockable_GetName@12 over a row-local
//   CCharString (in no PDB set); now the member on engine/CCombatSequence_VillagerComboUnblockable.h (_VIRTUAL_MODEL), the landed GetName form (0x008B3890).
//   The ??_G row 0x008B4860 (this run) emits the class vtable, whose slot 2 this is (vtgate2).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCE_VILLAGERCOMBOUNBLOCKABLE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "fable_string.h"
#include "engine/CCombatSequence_VillagerComboUnblockable.h"

CCharString CCombatSequence_VillagerComboUnblockable::GetName() const
{
    return CCharString("COMBAT_SEQUENCE_VILLAGER_COMBO_ATTACK_UNBLOCKABLE", -1);
}
