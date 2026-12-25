// std::sort_heap(pair* first, pair* last, CKeyPairCompareLess comp) -- SGI sort_heap over the scripted-entity persist table (unsigned __int64 UID, CPersistInfo): pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@0V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBB9D0, length 135 bytes (+ int3 padding), `ret 4`.
// Identity: the callee is the landed SGI `__pop_heap` @ 0x00CBA750 over pair<unsigned __int64,
// NScript::CRuntimeScriptedEntityPersist::CPersistInfo> (0x18 bytes: the 0x2AAAAAAB / sar 2 stride here); element
// model reused from that source (Ego_r.pdb CPersistInfo: UID +0, PersistScript +8).
// Callees: __pop_heap @ 0x00CBA750 (out of line, __fastcall, `ret 24h`), CCharString copy constructor @ 0x0099EC30.
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline. The value copy in the argument area is the implicit pair copy: four dword moves (the two
// 64-bit keys), then the PersistScript string through its out-of-line copy constructor.
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Tp, class _Cmp, class _Dist> void __fastcall __pop_heap(_It, _It, _It, _Tp, _Cmp, _Dist*);
template <class _It, class _Cmp> void __fastcall sort_heap(_It, _It, _Cmp);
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


inline void __pop_heap_aux(SPersistPair* first, SPersistPair* last, SPersistPair*, CKeyPairCompareLess_T comp)
{
    std::__pop_heap(first, last - 1, last - 1, SPersistPair(*(last - 1)), comp, (int*)0);
}

inline void pop_heap(SPersistPair* first, SPersistPair* last, CKeyPairCompareLess_T comp)
{
    __pop_heap_aux(first, last, (SPersistPair*)0, comp);
}

namespace std {
template <> void __fastcall sort_heap(SPersistPair* first, SPersistPair* last, CKeyPairCompareLess_T comp)
{
    while (last - first > 1)
        pop_heap(first, last--, comp);
}
}
