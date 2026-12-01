// Leaf: ?IsValid@CCombatSequence_BanditUnblockableAttack@@UBE_NXZ
// CCombatSequence_BanditUnblockableAttack::IsValid() -- valid unless the target has a combat component that is not vulnerable to unblockable attacks
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00906330, length 70 bytes (+ int3 padding).
// Callees: CVectorMap lower bound 0x004365B0 (the expanded PeekTC of the target's TCI_COMBAT, 0x30), CTCCombat::IsVulnerableToUnblockableAttack @ 0x007331C0.
// HP33 (2026-12-01, F560-1): onto engine/CCombatSequence_BanditUnblockableAttack.h (_VIRTUAL_MODEL) over engine/CCombatSequenceBase.h
//   (FABLE_RETAIL_CCOMBATSEQUENCEBASE + HP33's _ACCESSORS: the protected inline FableWin.pdb GetTarget const), the engine CThing PeekTC
//   (FABLE_RETAIL_CTHING_GETTC_EXPANDED, the 0x00909A00 form) and engine/CTCCombat.h (HP33's _ISVULNERABLETOUNBLOCKABLEATTACK). Was the row-local
//   CThing / CTCCombat_Calls / CCombatSequenceBase_Retail models and the stand-in self ?IsValid@CCombatSequence_BanditUnblockableAttack_Retail@@UAE_NXZ.
#include <stddef.h>
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISVULNERABLETOUNBLOCKABLEATTACK
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATSEQUENCE_BANDITUNBLOCKABLEATTACK_VIRTUAL_MODEL
#include "engine/C3DVector.h"
#include "engine/CVectorMap.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"
#include "engine/CCombatSequence_BanditUnblockableAttack.h"
bool CCombatSequence_BanditUnblockableAttack::IsValid() const
{
    const CTCCombat* combat;
    if (GetTarget().PeekTC(TCI_COMBAT, &combat) && !combat->IsVulnerableToUnblockableAttack())
        return false;
    return true;
}
