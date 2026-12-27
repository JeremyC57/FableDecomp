// std::pair<CIntelligentPointer<CThing>, long> * std::__copy_ptrs<std::pair<CIntelligentPointer<CThing>, long> *, std::pair<CIntelligentPointer<CThing>, long> *>(std::pair<CIntelligentPointer<CThing>, long> *, std::pair<CIntelligentPointer<CThing>, long> *, std::pair<CIntelligentPointer<CThing>, long>
// Leaf: ??$__copy_ptrs@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@PAU12@@std@@YIPAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00788FE6.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_PASS22_FLARE_ABI
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)
class CThing;
namespace std {
template <> pair<CIntelligentPointer<CThing>, long>* __fastcall __copy(pair<CIntelligentPointer<CThing>, long>*, pair<CIntelligentPointer<CThing>, long>*, pair<CIntelligentPointer<CThing>, long>*, const random_access_iterator_tag&, int*);   // 0x00788F76
template pair<CIntelligentPointer<CThing>, long>* __fastcall __copy_ptrs(pair<CIntelligentPointer<CThing>, long>*, pair<CIntelligentPointer<CThing>, long>*, pair<CIntelligentPointer<CThing>, long>*, const __false_type&);
}
