// vector<CDefPointer<const CThingBaseDef> >::_M_allocate_and_copy(unsigned int n, const CDefPointer<const CThingBaseDef>* first, const CDefPointer<const CThingBaseDef>* last) -- STLport growth helper of the hero-morph tattoo vector: allocate n def pointers and copy-construct [first, last) into the block (add-ref'ing each def), return it
// Leaf: ?_M_allocate_and_copy@CDefPointerVector
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0071F2E0, 79 bytes, `ret 0Ch` (thiscall: n, first, last; `this` is never
//   read -- the allocator is empty).
// Label correction: the catalog "Vector_AllocAndCopy_CountedPtr_4byte" is descriptive; its only caller is the reallocating
//   arm of vector<CDefPointer<const CThingBaseDef> >::operator= @ 0x00721150 (call site 0x00721182).
// Callee: malloc @ 0x00BFEA0E (allocator<T>::allocate: `n != 0 ? malloc(n * 4) : 0`).
// Shape: STLport `_M_allocate_and_copy(n, first, last) { pointer result = allocate(n);
//   __uninitialized_copy(first, last, result, __false_type()); return result; }` with the copy loop inlined: the
//   destination walks as `edi + ecx` (source plus a fixed difference) behind the placement-new null test, and the
//   CDefPointer copy constructor stores the pointer before its add-ref null test (`mov [esi],edx ; je ; inc [edx+4]`).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
class CThingBaseDef;
template CDefPointer<const CThingBaseDef>* std::vector<CDefPointer<const CThingBaseDef> >::_M_allocate_and_copy<const CDefPointer<const CThingBaseDef>*>(unsigned int, const CDefPointer<const CThingBaseDef>*, const CDefPointer<const CThingBaseDef>*);
