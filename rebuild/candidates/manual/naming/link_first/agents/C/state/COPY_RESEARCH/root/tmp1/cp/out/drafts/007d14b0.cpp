// std::__copy(CShoveHaPennyRegionDef* first, CShoveHaPennyRegionDef* last, CShoveHaPennyRegionDef* result, const random_access_iterator_tag&, int*) -- STLport counted forward copy of shove-ha'penny region defs through the def's implicit assignment (VC7.1 unrolls the counted loop four times); returns the end of the output
// Leaf: ??$__copy@
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D14B0, 752 bytes, /Gr `__fastcall` (first ecx, last edx), `ret 0Ch` (result,
//   the tag reference and the _Distance* tag on the stack).
// Identity: the element is CShoveHaPennyRegionDef (0x30 bytes: the divide-by-48 multiply, the vtable 0x0124383C its
//   copy constructor stores in the sibling vector helpers 0x007D22F0 / 0x007D2370 / 0x007D23B0, Ego_r.pdb Start / Score
//   at +0x28 / +0x2C); the CTavernGameShoveHaPennyDef::Regions vector's erase/assign copy. The catalog's
//   "memcpy_Entity_48byte_Blocks" is descriptive.
// Shape: STLport _algobase.h `for (_Distance __n = __last - __first; __n > 0; --__n) { *__result = *__first;
//   ++__first; ++__result; } return __result;` with the implicit assignment inline (the vptr is not copied; the six
//   CResource words, PDefManager, GlobalIndex, each flag bit by read-modify-write, then Start / Score through integer
//   registers); the call-free body lets VC7.1 unroll the loop by four (`(n - 4) / 4 + 1` passes, then the remainder).
// Layout: engine/CShoveHaPennyRegionDef.h (0x30 bytes, Start +0x28, Score +0x2C) on engine/CDefClassBase.h (0x25 bytes, pack(1)); was row-local copies of the def classes.
// Inline-budget: FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_FORCEINLINE (engine/CDefClassBase.h) -- CDefClassBase's member copy with the CResource copy in it, written out and
//   expanded at every copied element, as Fable.exe shows it. With the implicit operator= the row is the same, but this unit's CShoveHaPennyRegionDef::operator=
//   then calls a ??4CDefClassBase of 102 bytes; the one in Fable.exe, 0x00431F10, has 77 bytes, and calls 0x00431F60 (inferred: written by another unit). The 102-byte copy is still in this object, but nothing uses it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_FORCEINLINE
#include "engine/CShoveHaPennyRegionDef.h"

namespace std {
struct random_access_iterator_tag { };

template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall __copy(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result,
                              const random_access_iterator_tag&, _Distance*)
{
    for (_Distance __n = __last - __first; __n > 0; --__n) {
        *__result = *__first;
        ++__first;
        ++__result;
    }
    return __result;
}

template CShoveHaPennyRegionDef* __fastcall __copy(CShoveHaPennyRegionDef*, CShoveHaPennyRegionDef*,
                                                   CShoveHaPennyRegionDef*, const random_access_iterator_tag&, int*);
}