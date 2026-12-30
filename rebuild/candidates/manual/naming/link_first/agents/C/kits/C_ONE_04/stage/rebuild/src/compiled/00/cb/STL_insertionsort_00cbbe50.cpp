// std::__insertion_sort over the 24-byte pairs of a unique id and its CPersistInfo -- every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@0V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBBE50, 86 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callees: 0x00CBB920 std::__linear_insert(first, last, value, comp) (manifest "NavigationPosition_InsertInOrder" is
// propagated; only this body calls it, `ret 1Ch` = the 0x18-byte value + the comparator), 0x0099EC30
// CCharString::CCharString(const CCharString&).
// Element: unsigned __int64 first, then CPersistInfo (engine/CRuntimeScriptedEntityPersist.h: the id and the script text); 0x18 bytes.
// Label: catalogued as `_Insertion_sort1<NGraphicAppearance::CMeshInfo*, CSortPrimaryMeshesFirst>` (propagated).
// Shape: the by-value `*i` is built in the argument area (`sub esp,18h ; mov eax,esp`): four dword moves, then the string's copy
// constructor on `[eax+10h]`.
#include "engine/CRuntimeScriptedEntityPersist.h"
#include "engine/CVectorMap.h"

namespace std {
template <class _It, class _Tp, class _Cmp> void __fastcall __linear_insert(_It, _It, _Tp, _Cmp);
template <class _It, class _Cmp> void __fastcall __insertion_sort(_It, _It, _Cmp);
}

typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo > SKeyedNameRecord;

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