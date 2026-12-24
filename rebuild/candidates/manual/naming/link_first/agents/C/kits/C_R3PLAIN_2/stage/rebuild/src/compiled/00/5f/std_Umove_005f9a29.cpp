// struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> * __fastcall std::uninitialized_fill_n<struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> *, unsigned int, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>>>(struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> *, unsigned int, struct std::pair<long, class CDefPointer<class CHeroAbilityDef const>> const &)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005F9A29.
// Leaf: ??$uninitialized_fill_n@PAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@IU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@0@PAU10@IABU10@@Z
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "stlport/fable_containers.h"
class CHeroAbilityDef;
typedef std::pair<long, CDefPointer<const CHeroAbilityDef> > CEntry;
template CEntry* __fastcall std::uninitialized_fill_n(CEntry*, unsigned int, const CEntry&);
