// std::__uninitialized_copy(const SThingEntry* first, const SThingEntry* last, SThingEntry* result, const __false_type&) -- pair<long, CIntelligentPointer<CThing> > elements: key, then the intelligent-pointer copy, return the end
// Leaf: ??$__uninitialized_copy@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A31D0, length 78 bytes, `ret 8`.
// Element: pair<long, CIntelligentPointer<CThing> > (12 bytes; Ego_r.pdb `_Pair_base<long,CIntelligentPointer<CThing>>`).
// STLport's pair copy constructor copies the key, then CIntelligentPointer<CThing>'s copy constructor at +4 (base
// constructor 0x00A01B10, the vtable 0x01238C6C store, SetPItem(other.GetPItem())), through a second dst pointer.
// Callers: 0x006A3A70 (vector fill, reached from the landed CTCCarrying::OnCreate 0x006A2540).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90.
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` from a /Gr TU (`__fastcall`: first
// in ecx, last in edx, result and the empty tag reference on the stack, `ret 8`): `for (; first != last; ++first,
// ++cur) _Construct(&*cur, *first);` -- a bottom-tested loop behind the `first == last` test, the placement new
// null-tests the destination, the advanced result is returned in eax.
// Label correction: the catalog's `_Uninit_copy<_Vector_const_iterator<_Vector_val<unsigned int,allocator<unsigned int> > >,
// unsigned int*,allocator<unsigned int> >` is a Dinkumware name propagated over all 40 rows of this chunk; retail's STL
// is STLport 4.x and the `ret 8`, the element stride and the placement null test name this body.
// Name: the retail caller 0x006A3A70 binds this address under this spelling (STLport 4.6; its neighbour 0x006A3220 is the __uninitialized_fill_n of the same vector).
// Shared headers now: the row had its own pointer, pair and class models in a namespace of its own.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"

typedef std::pair<long, CIntelligentPointer<CThing> > Entry;
template Entry* __fastcall std::__uninitialized_copy<Entry*, Entry*>(Entry*, Entry*, Entry*, const std::__false_type&);
