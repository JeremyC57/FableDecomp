// std::__linear_insert(pair<long, CRandomAppearanceMorph::CSkeletalMorph>* first, pair<long, CRandomAppearanceMorph::CSkeletalMorph>* last, pair<long, CRandomAppearanceMorph::CSkeletalMorph> value, CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> comp) -- STLport sort helper: shift [first, last) up one slot and put value at first when it sorts before *first, else run the unguarded insert
// Leaf: ??$__linear_insert@PAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@U12@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@std@@YIXPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@0U10@V?$CKeyPairCompareLess@JVCSkeletalMorph@CRandomAppearanceMorph@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086C620, 107 bytes.
// Callees: __copy_backward(first, last, result, const random_access_iterator_tag&, ptrdiff_t*) 0x0086A4A0,
//          __unguarded_linear_insert(last, value, comp) 0x0086A6E0.
// The twin of 0x0076AAE0 for a record {long key; 12-byte POD value}: the key compare is signed (`jge`)
// and the element's copy constructor copies the POD member as a unit at +4 (`add eax,4`).
// Shape: the code is STLport `__linear_insert(first, last, val, comp)` from a /Gr TU (GOTCHAS: SGI/STLport
// algorithm templates are __fastcall: first in ecx, last in edx, the 16-byte value and the 4-byte
// empty comparator on the stack, `ret 14h`). The comparator's operator() is inlined (`cmp edi,[esi] ;
// jge` = signed key less-than); copy_backward reaches __copy_backward with the iterator tag bound to
// a const reference -- the empty temporary is homed in the comparator's dead argument slot (`lea
// eax,[esp+20h]`) -- and a null distance pointer; the record has a user memberwise copy constructor,
// so the by-value value for __unguarded_linear_insert is built in the argument area (`sub esp,10h ;
// mov eax,esp`) after the comparator push.
// B_SH_SORT_SKELMORPH (2026-12-22): the row-local models the notes above mention are replaced by the shared headers. Bytes unchanged.
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_SORT_INTERNALS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CVectorMap.h"
typedef std::pair<long, CRandomAppearanceMorph::CSkeletalMorph> TElem;
typedef CKeyPairCompareLess<long, CRandomAppearanceMorph::CSkeletalMorph> TLess;
template void __fastcall std::__linear_insert(TElem*, TElem*, TElem, TLess);
