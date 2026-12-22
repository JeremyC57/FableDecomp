// std::__uninitialized_copy for CDefPointer<const CMeleeCombatAbilityDef> ranges -- STLport 4.6: placement-copy [first, last) to result and return the advanced destination
// Leaf: ??$__uninitialized_copy@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00737190, 45 bytes. The copy constructor bumps the reference count when the object is present. Fastcall: first in ecx, last in edx.
// Element: CTCCombat's ability lists; caller _M_insert_overflow 0x00739BC0.
// B_SH_VECOVF_POD (2026-12-22): the body is the shared stlport/fable_containers.h one, instantiated on the real element type; the row-local model is gone. Bytes unchanged.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CDEFSTRINGTABLE
// Leaf: ??$__uninitialized_copy@PAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCMeleeCombatAbilityDef@@@@PAV1@00ABU__false_type@0@@Z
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
template AbilityPtr* FABLE_FASTCALL std::__uninitialized_copy<AbilityPtr*, AbilityPtr*>(AbilityPtr*, AbilityPtr*, AbilityPtr*, const std::__false_type&);
