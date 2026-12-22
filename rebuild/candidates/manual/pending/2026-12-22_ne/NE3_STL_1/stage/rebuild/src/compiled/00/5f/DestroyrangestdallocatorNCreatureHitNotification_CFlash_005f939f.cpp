// std::__destroy_aux<CDefPointer<const CHeroAbilityDef>*>(first, last, __false_type) -- destroy a range of definition pointers
// Leaf: ??$__destroy_aux@PAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@YIXPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F939F.
// Identity: a landed caller binds this spelling.
// Form of the landed 0x00580A0B.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
namespace std {
template void __destroy_aux<CDefPointer<const CHeroAbilityDef>*>(CDefPointer<const CHeroAbilityDef>*, CDefPointer<const CHeroAbilityDef>*, const __false_type&);
}
