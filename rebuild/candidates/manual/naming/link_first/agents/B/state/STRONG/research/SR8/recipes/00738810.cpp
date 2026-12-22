// std::__find<CDefPointer<const CMeleeCombatAbilityDef>*, CDefPointer<const CMeleeCombatAbilityDef> > -- STLport 4.6 _algobase.c random-access find
// Leaf: ??$__find@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@V1@@std@@YIPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@0ABV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738810, 112 bytes, __fastcall (/Gr). Caller: CTCCombat::RemoveMeleeFlourishAbility 0x007366C0 (its inline std::remove
//   over AbilityList, vector<CDefPointer<const CMeleeCombatAbilityDef> > at +0x2c).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_EQUAL
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
class CMeleeCombatAbilityDef;
typedef CDefPointer<const CMeleeCombatAbilityDef> CAbilityPointer;

template CAbilityPointer* FABLE_FASTCALL std::__find<CAbilityPointer*, CAbilityPointer>(CAbilityPointer*, CAbilityPointer*,
    const CAbilityPointer&, const std::random_access_iterator_tag&);
