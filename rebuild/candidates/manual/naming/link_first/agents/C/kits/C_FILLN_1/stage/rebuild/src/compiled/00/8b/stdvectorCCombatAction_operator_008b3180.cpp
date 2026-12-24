// std::vector<CCombatAction>::operator=(const vector&) -- Assign existing elements or rebuild storage as required.
// Leaf: ??4?$vector@VCCombatAction@@V?$allocator@VCCombatAction@@@std@@@std@@QAEAAV01@ABV01@@Z
// Identity: proven. Own destruction008b3010 reused by original CCombatAction vector growth008b3430; original CCombatAction8 consists of CCountedPointer<CCombatActionBase>. Original STLport vector copy assignment with allocate/copy/destroy/free paths. Real typed base/proxy hierarchy and genuine helper loops; tag parameters unnamed and never read or written.
// Layout: vector12, original element8, exact scalar malloc/free thunks and explicit nontrivial element semantics. No direct concrete element this layout beyond recovered original members.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"
template std::vector<CCombatAction>& std::vector<CCombatAction>::operator=(const std::vector<CCombatAction>&);
