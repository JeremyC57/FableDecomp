// std::__insertion_sort(T* first, T* last, CKeyPairCompareLess comp) with T = pair<unsigned __int64, CPersistInfo> -- STLport insertion sort over 24-byte records: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@0V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBBE50, 86 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callees: 0x00CBB920 std::__linear_insert(first, last, value, comp) (manifest "NavigationPosition_InsertInOrder" is
// propagated; only this body calls it, `ret 1Ch` = the 0x18-byte value + the comparator), 0x0099EC30
// CCharString::CCharString(const CCharString&).
// Element: the callee orders on a 64-bit unsigned key (`cmp hi ; ja/jb ; cmp lo ; jae`), assigns two more dwords and
// then a CCharString (operator= @ 0x0099EFB0) at +0x10; 0x18 bytes with 8-byte alignment (4 trailing pad bytes).
// Label: catalogued as `_Insertion_sort1<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>` (propagated).
// Shape: the record has an explicit memberwise copy constructor, so the by-value `*i` is built in the argument area
// (`sub esp,18h ; mov eax,esp`): four dword moves, then the string copy constructor on `[eax+10h]`. It must be ONE flat
// record: a pair<u64, struct{long, long, CCharString}> makes VC7.1 strength-reduce `&i->second.m_name` into a second
// induction register (`lea edi,[esi+10h]` hoisted, `[edi-8]`/`[edi-4]` loads) and reload the comparator every pass.
#include "engine/CRuntimeScriptedEntityPersist.h"
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Tp, class _Cmp> void __fastcall __linear_insert(_It, _It, _Tp, _Cmp);
template <class _It, class _Cmp> void __fastcall __insertion_sort(_It, _It, _Cmp);
}

namespace std { template <> struct pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > {                 // 0x18 bytes, 8-byte alignment
    unsigned __int64 m_key;               // +0x00 sort key
    long m_value0;                        // +0x08
    long m_value1;                        // +0x0c
    CCharString m_name;                   // +0x10
    pair(const pair& o) : m_key(o.m_key), m_value0(o.m_value0), m_value1(o.m_value1), m_name(o.m_name) { }
}; }
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > SKeyedNameRecord;

template <> class CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > { public:              // 4-byte comparator functor passed by value
    void* m_context;
};
typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > CKeyPairCompareLess_T;


namespace std {
template <> void __fastcall __insertion_sort(SKeyedNameRecord* first, SKeyedNameRecord* last, CKeyPairCompareLess_T comp)
{
    if (first == last)
        return;
    for (SKeyedNameRecord* i = first + 1; i != last; ++i)
        std::__linear_insert(first, i, *i, comp);
}
}
