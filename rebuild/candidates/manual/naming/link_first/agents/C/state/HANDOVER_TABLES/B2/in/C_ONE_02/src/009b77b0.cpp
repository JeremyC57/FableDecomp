// std::__push_heap over std::pair<unsigned long, CDefinitionManager::CDefClassInfo> -- percolate a class entry up a max-heap ordered by its CRC key, then destroy the by-value argument
// Leaf: ??$__push_heap@PAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@HU12@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@std@@YIXPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@0@HHU10@V?$CKeyPairCompareLess@KVCDefClassInfo@CDefinitionManager@@@@@Z
// Retail: Fable.exe @ 0x009B77B0, 192 bytes incl. int3 padding. Callees: CCharString::operator= 0x0099EFB0, CArray<unsigned long>::operator= 0x0045BC09,
// free 0x00BFEA14, CCharString::~CCharString 0x0099EAE0.
// Shape: STLport's __push_heap (`hole > top` test, rotated loop) over a 24-byte element (`lea eax,[edi+edi*2]` * 8): unsigned long key +0, CDefClassInfo +4
// (CCharString Name, AllocFunc, CArray<unsigned long> GlobalIndices); the key test is unsigned (`jae`). /Gr: first=ecx, hole=edx; `ret 20h`.
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CArray.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_CDEFCLASSINFO_NAMED
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

template <class K, class V> class CKeyPairCompareLess { public:
    bool operator()(const std::pair<K, V>& a, const std::pair<K, V>& b) const { return a.first < b.first; }
};
typedef std::pair<unsigned long, CDefinitionManager::CDefClassInfo> CDefClassInfoPair;   // 24 bytes
typedef CKeyPairCompareLess<unsigned long, CDefinitionManager::CDefClassInfo> CDefClassInfoLess;

namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp)
{
    for (_Distance __parent = (__holeIndex - 1) / 2; __holeIndex > __topIndex && __comp(*(__first + __parent), __val); __parent = (__holeIndex - 1) / 2) {
        *(__first + __holeIndex) = *(__first + __parent);
        __holeIndex = __parent;
    }
    *(__first + __holeIndex) = __val;
}
}
template void __fastcall std::__push_heap(CDefClassInfoPair*, int, int, CDefClassInfoPair, CDefClassInfoLess);
