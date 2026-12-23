// std::remove_copy over CDefPointer<const CMeleeCombatAbilityDef> -- STLport 4.6 _algo.h: copy every element that is not `val` down, return the new end
// Leaf: ??$remove_copy@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@V1@@std@@YIPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@00ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738720, 92 bytes, __fastcall (/Gr), `ret 8`. Caller: the inline std::remove of CTCCombat::RemoveMeleeFlourishAbility 0x007366C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_EQUAL
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "stlport/targeting_algorithms.h"
class CMeleeCombatAbilityDef;
typedef CDefPointer<const CMeleeCombatAbilityDef> CAbilityPointer;

template CAbilityPointer* FABLE_FASTCALL std::remove_copy<CAbilityPointer*, CAbilityPointer*, CAbilityPointer>(CAbilityPointer*, CAbilityPointer*,
    CAbilityPointer*, const CAbilityPointer&);
