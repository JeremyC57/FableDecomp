// std::__partial_sort(T* first, T* middle, T* last, T*, CKeyPairCompareLess comp) with T = pair<unsigned __int64, CPersistInfo> -- SGI partial_sort core for (UID, persist info) pairs: heapify [first, middle), pop every smaller later element into the heap, then sort the heap
// Leaf: ??$__partial_sort@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@U12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@000V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBBEB0, length 123 bytes (`ret 0Ch`: last, the value-type tag pointer and the comparator on the
// stack; first/middle in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's "CEditPrimitiveStats::CopySort" is propagated and wrong: the callees are the same instantiation's
// __make_heap @ 0x00CBAAB0 (first, middle, comp, (T*)0, (Distance*)0), __pop_heap @ 0x00CBA750 and sort_heap @ 0x00CBB9D0, over
// pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> (0x18 bytes).
// Callees: also CCharString::CCharString(const CCharString&) @ 0x0099EC30 (the by-value T(*i) copy built in the argument area).
// Shape: the comparator kept in ebp and pushed by value each time; the loop `for (i = middle; i < last; ++i)` re-reads `last` from its
// argument slot; the inline CKeyPairCompareLess is the unsigned 64-bit `(*i).first < (*first).first` (`ja` skip, `jb` take, then the
// low words with `jae`), whose loaded words are reused for the T(*i) copy.
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Cmp, class _Tp, class _Dist> void __fastcall __make_heap(_It, _It, _Cmp, _Tp*, _Dist*);
template <class _It, class _Tp, class _Cmp, class _Dist> void __fastcall __pop_heap(_It, _It, _It, _Tp, _Cmp, _Dist*);
template <class _It, class _Cmp> void __fastcall sort_heap(_It, _It, _Cmp);
template <class _It, class _Tp, class _Cmp> void __fastcall __partial_sort(_It, _It, _It, _Tp*, _Cmp);
}

#include "engine/CRuntimeScriptedEntityPersist.h"
typedef NScript::CRuntimeScriptedEntityPersist::CPersistInfo CPersistInfo_T;

namespace std { template <> struct pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > {                        // std::pair<unsigned __int64, CPersistInfo_T> (0x18 bytes, 8-aligned)
    unsigned __int64 first;                  // +0x00
    CPersistInfo_T     second;                 // +0x08
}; }
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > SPersistPair;

template <> class CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > { public:                 // CKeyPairCompareLess<unsigned __int64, CPersistInfo_T>: empty, passed by value
    bool operator()(const SPersistPair& a, const SPersistPair& b) const { return a.first < b.first; }
};
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > CKeyPairCompareLess_T;


inline void make_heap(SPersistPair* first, SPersistPair* last, CKeyPairCompareLess_T comp)
{
    std::__make_heap(first, last, comp, (SPersistPair*)0, (int*)0);
}

namespace std {
template <> void __fastcall __partial_sort(SPersistPair* first, SPersistPair* middle, SPersistPair* last, SPersistPair*, CKeyPairCompareLess_T comp)
{
    make_heap(first, middle, comp);
    for (SPersistPair* i = middle; i < last; ++i)
        if (comp(*i, *first))
            std::__pop_heap(first, middle, i, SPersistPair(*i), comp, (int*)0);
    std::sort_heap(first, middle, comp);
}
}
