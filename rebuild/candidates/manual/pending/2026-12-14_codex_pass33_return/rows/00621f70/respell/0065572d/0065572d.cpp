// Flags: /O2 /Oy /W3 /Os
// Leaf: ??$fill@PAV?$CIntelligentPointer@VCThing@@@@V1@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0ABV1@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
class CThing;
#include "engine/CIntelligentPointer.h"
namespace std {
template<class Iterator,class T> void __fastcall fill(Iterator first,Iterator last,const T& value)
{
    for (; first != last; ++first)
        *first = value;
}
template void __fastcall fill<CIntelligentPointer<CThing>*,CIntelligentPointer<CThing> >(CIntelligentPointer<CThing>*,CIntelligentPointer<CThing>*,const CIntelligentPointer<CThing>&);
}
