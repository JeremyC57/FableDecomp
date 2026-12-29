// CIntelligentPointer<CThing> * std::__copy_backward_ptrs<CIntelligentPointer<CThing> *, CIntelligentPointer<CThing> *>(CIntelligentPointer<CThing> *, CIntelligentPointer<CThing> *, CIntelligentPointer<CThing> *, std::__false_type const &)
// Leaf: ??$__copy_backward_ptrs@PAV?$CIntelligentPointer@VCThing@@@@PAV1@@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655E40.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#pragma optimize("s", on)
class CThing;
namespace std {
template <> CIntelligentPointer<CThing>* __fastcall __copy_backward(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, const random_access_iterator_tag&, int*);   // 0x00655884
template CIntelligentPointer<CThing>* __fastcall __copy_backward_ptrs(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, const __false_type&);
}
