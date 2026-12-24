// struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> * __fastcall std::__copy_ptrs<struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> const *, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> *>(struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> const *, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> const *, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> *, struct std::__false_type const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F911D.
// Leaf: ??$__copy_ptrs@PBU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CHeroAbilityDef.h"
template std::pair<long, CDefPointer<CHeroAbilityDef const> > * std::__copy_ptrs<std::pair<long, CDefPointer<CHeroAbilityDef const> > const *, std::pair<long, CDefPointer<CHeroAbilityDef const> > * >(std::pair<long, CDefPointer<CHeroAbilityDef const> > const *, std::pair<long, CDefPointer<CHeroAbilityDef const> > const *, std::pair<long, CDefPointer<CHeroAbilityDef const> > *, const std::__false_type&);
