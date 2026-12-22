// std::__destroy_aux for CDefPointer<const CMeleeCombatAbilityDef> ranges -- STLport 4.6: destroy every element of [first, last)
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00738C20, 50 bytes. Each element releases its object (count at +4, virtual slot 1 at zero) and nulls its field. Fastcall: first in ecx, last in edx.
// Element: CTCCombat's ability lists; callers 0x00736590 and 0x00739BC0.
// B_SH_VECOVF_POD (2026-12-22): the body is the shared stlport/fable_containers.h one, instantiated on the real element type; the row-local model is gone. Bytes unchanged.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CDEFSTRINGTABLE
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@0ABU__false_type@0@@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_ALLOCATE
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_DEALLOCATE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CMeleeCombatAbilityDef.h"
typedef CDefPointer<const CMeleeCombatAbilityDef> AbilityPtr;
template void __fastcall std::__destroy_aux<AbilityPtr*>(AbilityPtr*, AbilityPtr*, const std::__false_type&);
