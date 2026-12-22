// std::vector<CDefPointer<const CMeleeCombatAbilityDef> >::_M_insert_overflow -- STLport 4.6: grow the storage around position
// Leaf: ?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00739BC0. Callees: __uninitialized_copy 0x00737190, __destroy_aux 0x00738C20.
// Element: CTCCombat's ability lists (AbilityList, UsableAbilityList of engine/CTCCombat.h).
// B_SH_VECOVF_POD (2026-12-22): the body is the shared stlport/fable_containers.h one, instantiated on the real element type; the row-local model is gone. Bytes unchanged.
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CDEFSTRINGTABLE
// Leaf: ?_M_insert_overflow@?$vector@V?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@@std@@@std@@IAEXPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@ABV3@ABU__false_type@2@I_N@Z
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
template void std::vector<AbilityPtr>::_M_insert_overflow(AbilityPtr*, const AbilityPtr&, const std::__false_type&, unsigned int, bool);
