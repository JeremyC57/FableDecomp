// std::__pop_heap_aux(std::pair<float, CCharString>* first, std::pair<float, CCharString>* last, std::pair<float, CCharString>*, CKeyPairCompareLess<float, CCharString> comp) -- SGI pop_heap front end for a heap of (float, name) pairs: move the back element out, put the root there and sift the old back element down
// Leaf: ??$__pop_heap_aux@PAU?$pair@MVCCharString@@@std@@U12@V?$CKeyPairCompareLess@MVCCharString@@@@@std@@YIXPAU?$pair@MVCCharString@@@0@00V?$CKeyPairCompareLess@MVCCharString@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D0D60, length 110 bytes, `ret 8` (the unused T* and the empty comparator on
//   the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr).
// Identity: the element is 8 bytes (`sar esi,3`) = { 4-byte key, CCharString }; the callee 0x004D0590 carries the manifest name
//   `_Adjust_heap<pair<float,CCharString>*,int,pair<float,CCharString>,CKeyPairCompareLess<float,CCharString>>`, so the row's
//   `_Pop_heap_0<pair<long,CMusicManager::CRegisteredMusicEntry>*,...>` label (a 0x18-byte element) is propagated.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30 (x2), CCharString::operator= @ 0x0099EFB0,
//   __adjust_heap @ 0x004D0590, CCharString::~CCharString @ 0x0099EAE0.
// Shape: STLport __pop_heap_aux with __pop_heap inlined: the T(*(last - 1)) temporary is the 8-byte frame local (key copied
//   as a dword, string copy-constructed), the pair's implicit assignment writes the root into the back slot, the local's
//   copy for __adjust_heap is built in the argument area, and the local is destroyed at the end.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "engine/CScriptInfo.h"
#include "engine/CVectorMap.h"
namespace std {
template <class RandomAccessIter, class Distance, class T, class Compare>
void __fastcall __adjust_heap(RandomAccessIter first, Distance holeIndex, Distance len, T value, Compare comp);   // 0x004D0590
template <class RandomAccessIter, class T, class Compare, class Distance>
inline void __fastcall __pop_heap(RandomAccessIter first, RandomAccessIter last, RandomAccessIter result, T value, Compare comp, Distance*)
{
    *result = *first;
    __adjust_heap(first, Distance(0), Distance(last - first), value, comp);
}
template <class RandomAccessIter, class T, class Compare>
void __fastcall __pop_heap_aux(RandomAccessIter first, RandomAccessIter last, T*, Compare comp)
{
    __pop_heap(first, last - 1, last - 1, T(*(last - 1)), comp, (int*)0);
}
template void __fastcall __pop_heap_aux(pair<float, CCharString>*, pair<float, CCharString>*, pair<float, CCharString>*, CKeyPairCompareLess<float, CCharString>);
}
