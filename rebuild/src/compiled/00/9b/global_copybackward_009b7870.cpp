// std::__copy_backward(pair<unsigned long, CDefinitionManager::CDefClassInfo>* first, pair* last, pair* result, const random_access_iterator_tag&, int*) -- SGI random-access copy_backward over (unsigned long, CDefinitionManager::CDefClassInfo) pairs: assign each element from the back, return the new start of the destination
// Leaf: ??$__copy_backward@PAU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@PAU12@H@std@@YIPAU?$pair@KVCDefClassInfo@CDefinitionManager@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009B7870, length 115 bytes, `ret 0Ch` (result, the iterator-tag reference and the
//   distance-type pointer on the stack; first/last in ecx/edx -- the SGI algorithm TUs are /Gr). The row's
//   `_Move_backward<pair<unsigned long,CDefClassInfo>*,...>` label is right on the element type; the function is STLport's
//   __copy_backward (copy_backward / the vector insert path), which has no _Move_backward.
// Layout: the element is 24 bytes (`imul 0x2AAAAAAB ; sar edx,2`): pair = { unsigned long first +0 ; CDefClassInfo second +4 },
//   CDefinitionManager::CDefClassInfo (Ego_r.pdb) = { CCharString Name +0 ; AllocFunc +4 ; GlobalIndices +8 (12 bytes) }.
// Callees: CCharString::operator= @ 0x0099EFB0, GlobalIndices' container operator= @ 0x0045BC09 (an out-of-line STLport
//   vector<unsigned long>::operator=; thiscall, `ret 4`).
// Shape: STLport
//     for (_Distance __n = __last - __first; __n > 0; --__n) *--__result = *--__last; return __result;
//   with the pair's and CDefClassInfo's implicit assignments inlined member by member (key word, Name by call, AllocFunc word,
//   GlobalIndices by call); the trip count lives in the dead `result` argument slot.
// Name fix (NF387, T3 nf383 0x009B7870 pilot): GlobalIndices' assignment binds STLport's
//   ??4?$vector@KV?$allocator@K@std@@@std@@QAEAAV01@ABV01@@Z at 0x0045BC09 (14 vector-context FableWin callers, NF383 R2) through the shared
//   CArray model; was the body-less local CArray<unsigned long>::operator=.

// CArray<T> is the shared engine/CArray.h model (Lionhead's CArray<T> : public STLport vector<T>, no fields of its own; the
// assignment is the generated one). FABLE_RETAIL_STLP_VECTOR_ASSIGN declares STLport's vector::operator= out of line, as retail
// calls it (vector<unsigned long>::operator= 0x0045BC09), so the generated CArray / CDefClassInfo assignments expand to that call.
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


namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                              _BidirectionalIter __result, const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}
}

typedef std::pair<unsigned long, CDefinitionManager::CDefClassInfo> CDefClassInfoPair;   // 24 bytes
template CDefClassInfoPair* __fastcall std::__copy_backward(CDefClassInfoPair*, CDefClassInfoPair*, CDefClassInfoPair*,
                                                            const std::random_access_iterator_tag&, int*);
