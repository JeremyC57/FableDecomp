// void std::__unguarded_linear_insert<std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer<CThing>>, CKeyPairCompareLess<long, CIntelligentPointer<CThing>>>(std::pair<long, CIntelligentPointer<CThing>> *, std::pair<long, CIntelligentPointer<CThing>>, CKeyPairCompareLess<
// Leaf: ??$__unguarded_linear_insert@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@U12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@U10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A2DC0, length 87 bytes (+ int3 padding), `ret 10h`.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, ::SetPItem @ 0x00A01B90, ::~CBaseIntelligentPointer
//   @ 0x00A01C10.
// Identity: called by __linear_insert 0x006A3830 (ecx = last, the 12-byte value and the empty comparator on the
//   stack). The catalog's "Vector_MoveBackElements" is a descriptive auto label; the body is STLport's
//   `__unguarded_linear_insert(__last, __val, __comp)` over the CVectorMap<long, CIntelligentPointer<CThing>> sort.
// Element: pair<long, CIntelligentPointer<CThing> > (12 bytes; model of the landed _Adjust_heap 0x006A3300): the
//   implicit operator= is the key move then SetPItem(other.GetPItem()); the by-value pair dies through the base
//   destructor at the end. The key compare is the signed `jl`/`jge`.
// Shape: /Gr TU (__fastcall); `next = last - 1` is kept in esi, the shifted-from key stays in eax between the
//   compare and the key store (`mov [edi],eax`).
// Name: the STLport 4.6 function of this body on the real element and comparator types, as its landed callers and callees spell
//   it.
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#define FABLE_RETAIL_STLP_UNGUARDED_LINEAR_INSERT_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"

class CThing;
typedef std::pair<long, CIntelligentPointer<CThing> > CThingEntry;
template void __fastcall std::__unguarded_linear_insert(std::pair<long, CIntelligentPointer<CThing> >*, std::pair<long, CIntelligentPointer<CThing> >, CKeyPairCompareLess<long, CIntelligentPointer<CThing> >);
