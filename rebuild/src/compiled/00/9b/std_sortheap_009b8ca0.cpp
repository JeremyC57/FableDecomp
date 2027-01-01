// std::sort_heap(SDefClassInfoEntry* first, SDefClassInfoEntry* last, CKeyPairCompareLess comp) -- SGI sort_heap over the definition manager's (CRC, CDefClassInfo) vector map: pop the root to the back until one element remains
// Leaf: ??$sort_heap@PAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@std@@YIXPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@0@0V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B8CA0, length 233 bytes, `ret 4`.
// Identity: the catalog label `_Sort_heap<pair<unsigned long,C3DHelperPoint>*,...>` is propagated over the
// byte-identical skeleton. Stride 0x18 (0x2AAAAAAB / sar 2); the callee 0x009B8770 (manifest `_Pop_heap<CTestQuest*,
// ...>`, also propagated) sits among the CDefClassInfo map's algorithm instantiations (0x009B77B0 _Push_heap,
// 0x009B8220 _Adjust_heap of pair<unsigned long, CDefinitionManager::CDefClassInfo>), and the inline element copy
// is exactly that pair: key, Name (CCharString copy), AllocFunc, GlobalIndices (STLport vector<unsigned long> copy:
// zero, malloc(n*4), memmove). Layout from the landed 0x009B8070 / 0x009B0AC0 sources (Ego_r.pdb names).
// Callees: __pop_heap @ 0x009B8770 (out of line, __fastcall), CCharString copy constructor @ 0x0099EC30,
// malloc @ 0x00BFEA0E, memmove @ 0x00BFEAE6.
// Shape: /Gr SGI algorithm TU -- `while (last - first > 1) pop_heap(first, last--, comp)` with pop_heap and
// __pop_heap_aux inline; the value copy is built in the argument area by the implicit pair / CDefClassInfo copy
// constructors with the real STLport vector copy inline (`_Vector_base(n, a)`: three zero stores, allocate,
// start/finish/end-of-storage, then the POD `__uninitialized_copy` -> `__copy_trivial` memmove). Vector model of
// the landed 0x00A85420 source.
template <class K, class V> class CKeyPairCompareLess;
#include "stlport/fable_containers.h"
namespace std {
template <class _It, class _Tp, class _Cmp, class _Dist> void __fastcall __pop_heap(_It, _It, _It, _Tp, _Cmp, _Dist*);
template <class _It, class _Cmp> void __fastcall sort_heap(_It, _It, _Cmp);
}
#include "fable_compiler.h"
#include "engine/CArray.h"

class CCharString { public:
    void* m_pData;
    CCharString(const CCharString& other);             // 0x0099EC30
    ~CCharString();                                    // 0x0099EAE0
};
class CDefClassBase;
class CDefinitionManager { public:
    class CDefClassInfo { public:                      // 0x14 bytes in retail
        CCharString Name;                       // +0x00
        CDefClassBase* (__cdecl* AllocFunc)();  // +0x04
        CArray<unsigned long> GlobalIndices;    // +0x08
    };
};
typedef std::pair<unsigned long, CDefinitionManager::CDefClassInfo > SDefClassInfoEntry;
template <> class CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo > { public:                    // empty, passed by value
    bool operator()(const SDefClassInfoEntry& a, const SDefClassInfoEntry& b) const { return a.first < b.first; }
};
typedef CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo > CKeyPairCompareLess_T;


inline void __pop_heap_aux(SDefClassInfoEntry* first, SDefClassInfoEntry* last, SDefClassInfoEntry*,
                           CKeyPairCompareLess_T comp)
{
    std::__pop_heap(first, last - 1, last - 1, SDefClassInfoEntry(*(last - 1)), comp, (int*)0);
}

inline void pop_heap(SDefClassInfoEntry* first, SDefClassInfoEntry* last, CKeyPairCompareLess_T comp)
{
    __pop_heap_aux(first, last, (SDefClassInfoEntry*)0, comp);
}

namespace std {
template <> void __fastcall sort_heap(SDefClassInfoEntry* first, SDefClassInfoEntry* last, CKeyPairCompareLess_T comp)
{
    while (last - first > 1)
        pop_heap(first, last--, comp);
}
}