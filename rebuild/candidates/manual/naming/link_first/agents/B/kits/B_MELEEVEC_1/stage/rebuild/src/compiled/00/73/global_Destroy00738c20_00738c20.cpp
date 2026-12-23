// std::__destroy_aux for CDefPointer<const CMeleeCombatAbilityDef> ranges -- STLport 4.6: destroy every element of [first, last)
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738C20, 50 bytes, __fastcall. Callers: CTCCombat's ability lists (0x007366C0, 0x00736590, 0x00739BC0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "stlport/fable_containers.h"
class CMeleeCombatAbilityDef;
typedef CDefPointer<const CMeleeCombatAbilityDef> CAbilityPointer;

template void __fastcall std::__destroy_aux<CAbilityPointer*>(CAbilityPointer*, CAbilityPointer*, const std::__false_type&);
