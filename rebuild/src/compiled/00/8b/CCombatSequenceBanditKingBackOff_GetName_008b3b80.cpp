// Leaf: ?GetName@CCombatSequence_BanditKingBackOff@@UBE?AVCCharString@@XZ
// CCombatSequence_BanditKingBackOff::GetName @ 008b3b80
// Real __fastcall member returning CCharString by value: this in ecx (unused),
// hidden UDT return pointer on the stack ([esp+8] after push esi), ret 4.
// Retail: push esi; mov esi,[esp+8]; push -1; push offset "..."; mov ecx,esi;
//         call CCharString::ctor(const char*,long); mov eax,esi; pop esi; ret 4
// The name string lives at 0x12788b0 (pushed as an immediate offset).
// Literal (NF418, 2026-11-25): was extern data `kNameStr` (table ?kNameStr@@3PADA -> 0x012788B0); now spelled at the use site:
//   "COMBAT_SEQUENCE_BANDIT_KING_BACK_OFF", retail's pooled literal at 0x012788B0 (/GF-merged ??_C@, NF418 CLASSIFICATION.tsv).
// Header port (NF546, 2026-11-30; PLAN2 P5a, NF524 port_onto_header / R522-7): the row-local model replaced by the shared
//   engine/CCombatSequence_BanditKingBackOff.h (opt-ins FABLE_RETAIL_CCHARSTRING FABLE_RETAIL_CCOMBATSEQUENCE_BANDITKINGBACKOFF_VIRTUAL_MODEL FABLE_RETAIL_CCOMBATSEQUENCEBASE); the member is defined on the real class as the header declares it (NF533-1), the PDB
//   spelling ?GetName@CCombatSequence_BanditKingBackOff@@UBE?AVCCharString@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITKINGBACKOFF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#include "fable_string.h"
#include "engine/CCombatSequence_BanditKingBackOff.h"

CCharString CCombatSequence_BanditKingBackOff::GetName() const
{
    return CCharString("COMBAT_SEQUENCE_BANDIT_KING_BACK_OFF", -1);
}
