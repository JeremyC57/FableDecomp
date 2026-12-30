// void std::sort<CIntelligentPointer<CThing> *, CDoNotUseBinaryPredicate>(CIntelligentPointer<CThing> *, CIntelligentPointer<CThing> *, CDoNotUseBinaryPredicate)
// Leaf: ??$sort@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x4c56e0d7@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x4c56e0d7@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080B4F0, oracle length 115 bytes.
// Name: the STLport function of this body; class and element names as in Ego_r.pdb / FableWin.pdb, whose library has the
//   counterpart (_X for STLport's __x).
// TU: one unit with 0x00805FE0, 0x00806910, 0x00806990, 0x00807320, 0x00807520, 0x008081B0, 0x00808230, 0x00808950, 0x00809650,
//   0x00809700, 0x00809F30, 0x0080A240, 0x0080AF70 (Option S thin rows): caller and function carry the same names, as in one
//   retail object file.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#define FABLE_RETAIL_STLP_UNGUARDED_INSERTION_SORT_AUX_BODY
#define FABLE_RETAIL_STLP_PARTIAL_SORT_BODY
#define FABLE_RETAIL_STLP_HEAP
#define FABLE_RETAIL_STLP_ADJUST_HEAP_BODY
#define FABLE_RETAIL_STLP_MAKE_HEAP_BODY
#define FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY
#define FABLE_RETAIL_STLP_SORT_HEAP_BODY
#define FABLE_RETAIL_STLP_ASTAR_PUSHHEAP_PASS23
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"

class CThing;

namespace std {
template <> CIntelligentPointer<CThing>* FABLE_FASTCALL __copy_backward(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*,
                                                                        CIntelligentPointer<CThing>*, const random_access_iterator_tag&, int*);   // 0x00655884
}

namespace {
class CDoNotUseBinaryPredicate {   // Ego_r.pdb / FableWin.pdb: the comparator of a random order
public:
    bool operator()(const CIntelligentPointer<CThing>& a, const CIntelligentPointer<CThing>& b) const
    {
        if (GFRandom(2, CMainGameComponent::Get()->GetWorldSeed()))
            return false;
        return true;
    }
};
}

namespace std { template void FABLE_FASTCALL sort(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CDoNotUseBinaryPredicate); }
namespace std { template void FABLE_FASTCALL __pop_heap(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>, CDoNotUseBinaryPredicate, int*); }
