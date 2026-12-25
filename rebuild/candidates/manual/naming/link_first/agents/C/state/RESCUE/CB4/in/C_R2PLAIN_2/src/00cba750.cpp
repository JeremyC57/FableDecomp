// std::__pop_heap(T* first, T* last, T* result, T value, CKeyPairCompareLess comp, int*) with T = pair<unsigned __int64, CPersistInfo> -- SGI pop_heap core for a heap of (UID, persist info) pairs: *result = *first, then sift `value` down from the root
// Leaf: ??$__pop_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@U12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@H@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@00U10@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBA750, length 137 bytes (+ int3 padding) (`ret 24h`: result, the 0x18-byte value, the
// comparator and the distance pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Label correction: the manifest's "CEditPrimitiveStats::CEditPrimitiveStats" is propagated and wrong; the callee 0x00CB9FA0 carries the
// manifest name `_Adjust_heap<std::pair<unsigned __int64,NScript::CRuntimeScriptedEntityPersist::CPersistInfo>*,int,...,CKeyPairCompareLess<...>>`,
// so this is the matching __pop_heap of the same instantiation (the landed 0x00A70280 is the pair<CCharString, C3DDummyObject> twin).
// Callees: CCharString::operator=(const CCharString&) @ 0x0099EFB0, CCharString::CCharString(const CCharString&) @ 0x0099EC30,
// __adjust_heap @ 0x00CB9FA0, CCharString::~CCharString @ 0x0099EAE0.
// Element: pair<unsigned __int64, CPersistInfo>, 0x18 bytes (Ego_r.pdb CPersistInfo: UID +0x00, PersistScript +0x08; +0x14 is padding).
// Shape: the pair's IMPLICIT assignment and copy constructor are inlined (four dword moves, then the string through its out-of-line
// member); the element count is the reciprocal multiply by 0x2AAAAAAB with `sar edx,2` (divide by 24); the by-value `value` parameter
// is destroyed by this callee at the end (only its CCharString has a destructor).
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Dist, class _Tp, class _Cmp> void __fastcall __adjust_heap(_It, _Dist, _Dist, _Tp, _Cmp);
template <class _It, class _Tp, class _Cmp, class _Dist> void __fastcall __pop_heap(_It, _It, _It, _Tp, _Cmp, _Dist*);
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


namespace std {
template <> void __fastcall __pop_heap(SPersistPair* first, SPersistPair* last, SPersistPair* result, SPersistPair value,
                           CKeyPairCompareLess_T comp, int*)
{
    *result = *first;
    std::__adjust_heap(first, 0, int(last - first), value, comp);
}
}
