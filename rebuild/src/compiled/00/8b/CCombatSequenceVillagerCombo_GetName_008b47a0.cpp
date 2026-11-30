// Leaf: ?GetName@CCombatSequence_VillagerCombo@@UBE?AVCCharString@@XZ
// CCombatSequence_VillagerCombo::GetName
// retail 0x008b47a0 : __fastcall CCharString GetName(CActionDoCreatureAction*)
//
// push esi
// mov esi,[esp+8]          ; esi = hidden struct-return buffer (CCharString*)
// push -1
// push 0x1278c5c           ; const char* literal
// mov ecx,esi
// call 0x99ebf0            ; CCharString::CCharString(this=esi, const char*, int=-1)
// mov eax,esi
// pop esi
// ret 4                    ; clean the return-buffer stack arg only
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCombatSequence_VillagerCombo.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOMBATSEQUENCE_VILLAGERCOMBO_VIRTUAL_MODEL FABLE_RETAIL_CCOMBATSEQUENCEBASE); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?GetName@CCombatSequence_VillagerCombo@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCE_VILLAGERCOMBO_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "fable_string.h"
#include "engine/CCombatSequence_VillagerCombo.h"

CCharString CCombatSequence_VillagerCombo::GetName() const
{
    return CCharString("COMBAT_SEQUENCE_VILLAGER_COMBO_ATTACK", -1);
}
