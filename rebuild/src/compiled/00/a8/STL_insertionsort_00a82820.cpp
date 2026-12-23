// std::__insertion_sort(pair<unsigned __int64, bool>* first, pair<unsigned __int64, bool>* last, CKeyPairCompareLess comp) -- STLport insertion sort over 16-byte pair<unsigned __int64, bool> records: every element after the first goes through the out-of-line __linear_insert(first, i, *i, comp)
// Leaf: ??$__insertion_sort@PAU?$pair@_K_N@std@@V?$CKeyPairCompareLess@_K_N@@@std@@YIXPAU?$pair@_K_N@0@0V?$CKeyPairCompareLess@_K_N@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A82820, 68 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the
// 4-byte comparator on the stack -- the SGI/STLport algorithm TUs are /Gr).
// Callee: 0x00A81C50 std::__linear_insert(first, last, value, comp) (manifest "InsertionSort_Callback_PairLong" is
// propagated; only this body calls it). That callee orders on a 64-bit unsigned key (`cmp hi ; ja/jb ; cmp lo ; jae`)
// and re-copies the byte at +8 with `mov cl,[..] ; mov [eax+8],cl`, so the element is pair<unsigned __int64, bool>.
// Label: catalogued as `_Insertion_sort1<pair<long,long>*, CKeyPairCompareLess<long,long> >` (propagated); the code is
// STLport's `__insertion_sort`.
// Shape: STLport's pair has an explicit memberwise copy constructor, so the by-value `*i` is built in the argument area
// (`sub esp,10h ; mov eax,esp`): two dword moves for the key, one byte move for the flag, no padding copied.
// Form (link names): explicit instantiation of the shared STLport 4.6 header body on the element and comparator of its caller 0x00A84160.
#define FABLE_RETAIL_STLP_INSERTION_SORT_BODY
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"

template void __fastcall std::__insertion_sort<std::pair<unsigned __int64, bool>*, CKeyPairCompareLess<unsigned __int64, bool> >(
    std::pair<unsigned __int64, bool>*, std::pair<unsigned __int64, bool>*, CKeyPairCompareLess<unsigned __int64, bool>);
