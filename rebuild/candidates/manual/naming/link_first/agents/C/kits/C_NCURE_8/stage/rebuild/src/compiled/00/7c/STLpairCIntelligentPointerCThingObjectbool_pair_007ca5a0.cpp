// std::pair<CIntelligentPointer<CThingObject>, bool>::pair(const CIntelligentPointer<CThingObject>& a, const bool& b) -- copy the intelligent pointer into `first` and the flag into `second`
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007CA5A0, length 46 bytes.
// Leaf: ??0?$pair@V?$CIntelligentPointer@VCThingObject@@@@_N@std@@QAE@ABV?$CIntelligentPointer@VCThingObject@@@@AB_N@Z
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50 (on `a`),
// SetPItem @ 0x00A01B90. Vtable 0x0125A858 = CIntelligentPointer<CThingObject> (landed sources).
// Label correction: the manifest's "CIntelligentPointer<const CThing>::CIntelligentPointer<const CThing>" is
// propagated. The body builds a pointer with the CIntelligentPointer<CThingObject> vtable at +0 and copies a
// byte argument read through a reference to +8 (`ret 8`): the STLport pair(const T1&, const T2&) of
// pair<CIntelligentPointer<CThingObject>, bool> -- the hero item-display queue element that the landed
// CTCHeroReceiveItems::GiveItems (0x007CA9E0) builds with `value_type(CIntelligentPointer<CThingObject>(item),
// false)`. The model is that landed row's (pair and pointer 1-aligned: PDB _Pair_base<..., bool> is 9 bytes).
// Shape: the base constructor, then the derived vtable store between the source load and the GetPItem call (the
// pointer copy constructor `SetPItem(other.GetPItem())`), then the flag copied through the reference.
// The pair is the shared stlport/fable_containers.h one: 9 bytes, because engine/CIntelligentPointer.h packs the pointer to 1.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33   // ??_G 0x0065D7BA is size code
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CThingObject;
typedef CIntelligentPointer<CThingObject> Ptr;
template struct std::pair<Ptr, bool>;
