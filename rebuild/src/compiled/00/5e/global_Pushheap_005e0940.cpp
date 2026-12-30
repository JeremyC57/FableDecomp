// _global::_Push_heap(pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >*, long, long, pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >, CKeyPairCompareLess<EAnimComponent,CIVCountedPointer<CAnimComponentBase> >) -- heap sift-up of the anim-component pairs by component key
// Leaf: ??$__push_heap@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@HU12@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIXPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@HHU10@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0940, 184 bytes, `ret 0x10`.  No direct callees
// (virtual slot 1 of the pointee).
// Model of the landed TU neighbour __unguarded_linear_insert @ 0x005E07F0 (same pair, same comparator).
// Element: std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > (8 bytes): a signed enum
// key (`cmp [parent],value.first ; jge`) and a one-word intrusive counted pointer whose pointee keeps
// its reference count at +4 and is freed through virtual slot 1.
// Link-time __fastcall (/Gr algorithm TU): first in ecx, hole in edx, then top, the 8-byte pair by
// value and the empty comparator (4 + 8 + 4 = 0x10).
// Shape: SGI/STLport `__push_heap`.  Each move is the pair's implicit operator=: the key store, then
// the inlined CIVCountedPointer::operator= (same-object skip; release the old pointee and clear the
// slot; adopt and add a reference).  After the final drop the by-value pair is destroyed here (the
// pointer's release with the pointee as `this`: `mov ecx,esi ; call [eax+4]`).

#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_STLP_ASTAR_REAL_PUSH_HEAP_PASS23   // __push_heap with its registers written out: this file is not compiled with /Gr
#define FABLE_RETAIL_STLP_POP_HEAP_AUX_PASS22           // defines FABLE_STLP_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CVectorMap.h"

template void std::__push_heap(std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >*, int, int,
                               std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >,
                               CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> >);
