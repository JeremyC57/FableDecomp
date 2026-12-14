// Byte-exact reconstruction of _Destroy_range<allocator<pair<unsigned_long,CAnimationEntry>>>
// retail 0x0065572d (31 bytes). __fastcall(first /*ecx*/, last /*edx*/, allocator /*stack*/).
// Element size 8. The element-destroy helper (retail 0x4a9760) is __fastcall: this=pair* in ecx,
// allocator pushed on the stack -> modelled as a real member taking the allocator by value.
// Retail was emitted favoring size (no register caching of the allocator slot; it re-pushes
// [esp+0xc] each iteration and enters the loop via jmp-to-condition), reproduced with
// #pragma optimize("s") under the harness's /O2 /Oy.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00621f70/respell/0065572d (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
