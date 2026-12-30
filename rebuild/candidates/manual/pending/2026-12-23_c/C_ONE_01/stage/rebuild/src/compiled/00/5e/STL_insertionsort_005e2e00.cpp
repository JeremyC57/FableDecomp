// std::__insertion_sort(SPriorityEntry* first, SPriorityEntry* last, CContextSensitivePriorityCompare comp) -- STLport insertion sort over (priority, CDefPointer<const CContextSensitiveItemDef>) pairs: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@std@@V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@std@@YIXPAU?$pair@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@0@0V?$CKeyPairCompareLess@W4EAnimComponent@@V?$CIVCountedPointer@VCAnimComponentBase@@@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E2E00, 69 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x005E26E0 __linear_insert(first, next, value, pred) (landed as global_InsertSortedEntry005e26e0; catalogued as
// the propagated CHitParameters::SetPHitMaterialDef).
// Label: catalogued as `_Insertion_sort1<pair<long, CDefPointer<CContextSensitiveItemDef const> >*,
// CContextSensitivePriorityCompare>` (Dinkumware name); the code is STLport's `__insertion_sort`.
// Shape: STLport's pair copy constructor plus CDefPointer's add-ref copy constructor build the by-value `*i` in the
// argument area (`sub esp,8 ; mov ecx,esp`): the priority dword, then the pointee pointer with `inc [eax+4]`
// (CAnimComponentBase::IVRefCount) behind a null test. Same model as the landed callee.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_MEMBER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_EARLY_RETURN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#include "engine/EAnimComponent.h"
#include "engine/CAnimComponentBase.h"
#include "engine/CIVCountedPointer.h"
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Tp, class _Cmp> void __fastcall __linear_insert(_It, _It, _Tp, _Cmp);
template <class _It, class _Cmp> void __fastcall __insertion_sort(_It, _It, _Cmp);
}
class CCountedPointee { public:
    virtual void Destroy(int flags);
    virtual void Delete();
    unsigned long IVRefCount;
};

typedef CIVCountedPointer<CAnimComponentBase> CDefPointer;

namespace std { template <> struct pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > {                   // std::pair<long, CDefPointer<const CContextSensitiveItemDef> >
    EAnimComponent first;                    // +0x00 priority
    CDefPointer second;                   // +0x04
    pair(const pair& o) : first(o.first), second(o.second) { }
}; }
typedef std::pair<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > SPriorityEntry;

template <> class CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > { public: // 4-byte comparator slot passed by value
    void* m_context;
};
typedef CKeyPairCompareLess<EAnimComponent, CIVCountedPointer<CAnimComponentBase> > CContextSensitivePriorityCompare;


namespace std {
template <> void __fastcall __insertion_sort(SPriorityEntry* first, SPriorityEntry* last, CContextSensitivePriorityCompare comp)
{
    if (first == last)
        return;
    for (SPriorityEntry* i = first + 1; i != last; ++i)
        std::__linear_insert(first, i, *i, comp);
}
}