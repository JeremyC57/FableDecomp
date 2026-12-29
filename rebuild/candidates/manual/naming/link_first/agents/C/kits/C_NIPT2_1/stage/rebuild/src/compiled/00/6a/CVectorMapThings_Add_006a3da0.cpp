// CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::Insert(const long&, const CIntelligentPointer<CThing>&) -- appends a {key, thing} pair to the vector at +0 and sets Dirty
// Leaf: ?Insert@?$CVectorMap@JV?$CIntelligentPointer@VCThing@@@@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@@QAEXABJABV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3DA0, length 84 bytes (+12 int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90,
// ~CBaseIntelligentPointer @ 0x00A01C10, the record vector's push_back @ 0x006A3CD0 (it copy-constructs the 12-byte record
// {key, CIntelligentPointer<CThing>} in place: key word, base constructor, vtable 0x01238C6C, SetPItem(other.GetPItem())).
// Label: the manifest "CTCScriptedControl::ClearLocked" is propagated (no direct call sites). Its neighbours are the sort
// helpers of a {long, T} key-pair vector (make_heap / sift-down 0x006A3B90..0x006A3E00, CKeyPairCompareLess), and
// the shape is the CVectorMap<K,V,CKeyPairCompareLess<K,V>>::Insert family of 0x006FCF40: vector {first, last, end} at +0,
// the empty Compare at +0xc, Dirty at +0xd.
// Name: FableWin.pdb 0x02218DD0 (one PDB); key type long as in the landed push_back 0x006A3CD0 that this function calls.
// Inline-budget: FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE (its Insert is __forceinline) -- no call site here: this row is the instance itself, written by the explicit instantiation below.
// Shape: the 12-byte stack record is a pair built by an inline constructor: the key word is stored first, then the
// CIntelligentPointer<CThing> copy constructor (base ctor, the source's GetPItem, the vtable store scheduled after that call,
// SetPItem); the record is passed by address to push_back and destroyed before the flag store (inner scope).
class CThing;
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
namespace std {
template <> void vector<pair<long, CIntelligentPointer<CThing> > >::push_back(const pair<long, CIntelligentPointer<CThing> >& value);   // 0x006A3CD0, called here, not expanded
}
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "engine/CVectorMap.h"

template void CVectorMap<long, CIntelligentPointer<CThing>, CKeyPairCompareLess<long, CIntelligentPointer<CThing> > >::Insert(const long& key, const CIntelligentPointer<CThing>& value);
