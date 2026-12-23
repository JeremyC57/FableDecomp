// std::__adjust_heap(std::pair<long,CIntelligentPointer<CThing> >*, long, long, std::pair<long,CIntelligentPointer<CThing> >, CKeyPairCompareLess) -- STLport heap sift-down of (long key, intelligent thing pointer) pairs by signed key, then __push_heap @ 0x006A2E20; destroys the by-value pair
// Flags: /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@std@@YIXPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CIntelligentPointer@VCThing@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006a3300, 218 bytes.
// Callees: CBaseIntelligentPointer ctor 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90,
// ~CBaseIntelligentPointer 0x00A01C10, _Push_heap 0x006A2E20 (same instantiation).
// first in ecx, hole in edx (link-time __fastcall); bottom, the 12-byte pair by value and the empty
// comparator follow (`ret 14h`); `top` lives in the `push ecx` slot.
// Element: pair<long, CIntelligentPointer<CThing> > = key +0, pointer (vptr +4, item +8), as the
// label says.  Shape: the element assignment is the implicit pair operator= = key dword move +
// CIntelligentPointer::operator= (GetPItem of the source, SetPItem on the destination); the argument
// copy is the implicit pair copy constructor = key, then base ctor + vtable store 0x01238C6C +
// Get/SetPItem; the generated destructor of the pointer stores no vtable and just calls the base
// destructor.  The key test is a SIGNED `jge`.  Model as the landed CTCBoss::SetHelperCreature
// 0x007AF310 (CBaseIntelligentPointer / CIntelligentPointer<T>).
// Name: the retail callers 0x006A34A0 and 0x006A3520 bind this address under this spelling (STLport 4.6); 0x006A2E20 is the __push_heap of the same sort.
// Shared headers now: the row had its own pointer, pair and class models in a namespace of its own.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_DECAL_HEAP
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"

typedef CIntelligentPointer<CThing> Handle;
typedef std::pair<long, Handle> Entry;
typedef CKeyPairCompareLess<long, Handle> Compare;
template void __fastcall std::__adjust_heap(Entry*, int, int, Entry, Compare);
