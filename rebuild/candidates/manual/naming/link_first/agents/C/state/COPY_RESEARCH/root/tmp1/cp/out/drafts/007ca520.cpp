// std::pair<CIntelligentPointer<CThingObject>, CUnprovenByte_007ca520>::pair(const pair& other) -- STLport pair copy constructor: copy the intelligent pointer (re-registering the item), then the 1-byte second
// Leaf: ??0?$pair@V?$CIntelligentPointer@VCThingObject@@@@VCUnprovenByte_007ca520@@@std@@QAE@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CA520, 47 bytes, thiscall `ret 4`, returns this.
// Identity (descriptive second): `first` is CIntelligentPointer<CThingObject> -- the inline copy stores vtable 0x0125A858, RTTI
//   .?AV?$CIntelligentPointer@VCThingObject@@@@ -- but no call, jump or reference reaches this COMDAT, so the 1-byte `second`
//   type is unproven (in the CTCHeroReceiveItems TU).
// Callees: CBaseIntelligentPointer() 0x00A01B10, CBaseIntelligentPointer::GetPItem 0x00A01B50 (on other.first), SetPItem 0x00A01B90.
// Shape (family K115, representative 0x004CBBB0): STLport `pair(const pair& __o) : first(__o.first), second(__o.second) {}` with
//   the K108 __forceinline intelligent-pointer copy constructor; emitted by an explicit instantiation of the pair.
#include "fable_compiler.h"
// The pointer classes are the shared engine/CIntelligentPointer.h; Fable.exe holds CIntelligentPointer<CThingObject>'s deleting destructor
// from a size-optimised unit (0x0065D7BA).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33
#include "engine/CIntelligentPointer.h"
class CUnprovenByte_007ca520 {                                            // descriptive: the pair's 1-byte second
public:
    unsigned char Value;
};
namespace std {
template <class _T1, class _T2> struct pair {
    _T1 first;                                              // +0x00
    _T2 second;                                             // +0x08
    pair(const pair<_T1, _T2>& __o) : first(__o.first), second(__o.second) { }
};
template struct pair<CIntelligentPointer<CThingObject>, CUnprovenByte_007ca520>;
}