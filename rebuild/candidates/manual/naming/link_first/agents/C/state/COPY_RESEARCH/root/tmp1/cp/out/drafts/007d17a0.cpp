// std::__copy_backward(CShoveHaPennyRegionDef* first, CShoveHaPennyRegionDef* last, CShoveHaPennyRegionDef* result, const random_access_iterator_tag&, int*) -- STLport counted backward copy of shove-ha'penny region defs through the def's implicit assignment (VC7.1 unrolls the counted loop four times); returns the start of the output
// Leaf: ??$__copy_backward@
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D17A0, 714 bytes, /Gr `__fastcall` (first ecx, last edx), `ret 0Ch` (result,
//   the tag reference and the _Distance* tag on the stack).
// Identity: called by vector<CShoveHaPennyRegionDef>::_M_fill_insert 0x007D24F0 (`push 0 ; push &tag ; push
//   old_finish` = __copy_backward_ptrs(.., __false_type) inline); the element is the 0x30-byte CShoveHaPennyRegionDef
//   of the sibling __copy 0x007D14B0. The catalog's "memmove_Entity_48byte_Backward" is descriptive.
// Shape: STLport _algobase.h `for (_Distance __n = __last - __first; __n > 0; --__n) *--__result = *--__last;
//   return __result;` with the implicit assignment inline (vptr skipped; six CResource words, PDefManager, GlobalIndex,
//   the three flag bits by read-modify-write, Start / Score); VC7.1 unrolls the call-free loop by four.
// Layout: engine/CShoveHaPennyRegionDef.h (0x30 bytes, Start +0x28, Score +0x2C) on engine/CDefClassBase.h (0x25 bytes, pack(1)); was row-local copies of the def classes.
// Inline-budget: FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_FORCEINLINE (engine/CDefClassBase.h) -- CDefClassBase's member copy with the CResource copy in it, written out and
//   expanded at every copied element, as Fable.exe shows it. With the implicit operator= the row is the same, but this unit's CShoveHaPennyRegionDef::operator=
//   then calls a ??4CDefClassBase of 102 bytes; the one in Fable.exe, 0x00431F10, has 77 bytes, and calls 0x00431F60 (inferred: written by another unit). The 102-byte copy is still in this object, but nothing uses it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_FORCEINLINE
#include "engine/CShoveHaPennyRegionDef.h"

namespace std {
struct random_access_iterator_tag { };

template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter __first, _RandomAccessIter __last,
                                              _BidirectionalIter __result, const random_access_iterator_tag&,
                                              _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n)
        *--__result = *--__last;
    return __result;
}

template CShoveHaPennyRegionDef* __fastcall __copy_backward(CShoveHaPennyRegionDef*, CShoveHaPennyRegionDef*,
                                                            CShoveHaPennyRegionDef*, const random_access_iterator_tag&,
                                                            int*);
}