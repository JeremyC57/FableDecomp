// InsertSortedEntry_005e26e0(SPriorityEntry* first, SPriorityEntry* next, SPriorityEntry value, CContextSensitivePriorityCompare pred) -- one insertion-sort step over (priority, def pointer) pairs: a value ranked before the first element shifts [first, next) up one slot and goes first, otherwise it is linearly inserted from `next` down
// Leaf: ??$__linear_insert@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@U12@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIXPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@0U10@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// Leaf: __linear_insert
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E26E0, length 132 bytes.
// Label correction: catalogued as CHitParameters::SetPHitMaterialDef (propagated; the real one is the landed
// 0x00868640); its only caller is _Insertion_sort1<pair<long, CDefPointer<CContextSensitiveItemDef const> >*,
// CContextSensitivePriorityCompare> @ 0x005E2E00, which passes (first, next, *next by value, pred).
// Callees: the element `_Copy_backward` @ 0x005E0A00 (`__fastcall` first, last, then dest, the empty tag and false
// on the stack), the unguarded linear insert @ 0x005E07F0 (`__fastcall` position, then the value by value and the
// predicate), the def pointee's virtual slot 1 at a zero count.
// Shape: a `__fastcall` static (first in ecx, next in edx, `ret 0Ch`); the priority compare is inlined
// (`value.first < first->first`); `*first = value` is the pair's memberwise assignment with the compare-first
// counted-pointer operator=; the tag temporary is homed in the dead predicate slot; the by-value pair argument is
// copied into the argument area (add-ref) and the callee's own by-value parameter released at the end.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/EAnimComponent.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > SPriorityEntry;
typedef CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > CContextSensitivePriorityCompare;

namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter, _RandomAccessIter, _BidirectionalIter, const random_access_iterator_tag&, _Distance*);   // 0x005E0A00
template <class _RandomAccessIter, class _Tp, class _Compare> void __fastcall __unguarded_linear_insert(_RandomAccessIter, _Tp, _Compare);               // 0x005E07F0
template <class _RandomAccessIter, class _Tp, class _Compare>
void __fastcall __linear_insert(_RandomAccessIter first, _RandomAccessIter next, _Tp value, _Compare pred)
{
    if (pred(value, *first)) {
        std::__copy_backward(first, next, next + 1, random_access_iterator_tag(), (int*)0);
        *first = value;
    } else {
        std::__unguarded_linear_insert(next, value, pred);
    }
}
template void __fastcall __linear_insert(SPriorityEntry*, SPriorityEntry*, SPriorityEntry, CContextSensitivePriorityCompare);
}
