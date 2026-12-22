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
