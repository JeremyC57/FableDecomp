// std::__copy<CCountedPointer<C3DClothPrimitive>*, CCountedPointer<C3DClothPrimitive>*, int> -- STLport 4.6 _algobase.h random-access copy: counted-pointer assignment per element (release the old block, bump the new).
// Leaf: ??$__copy@PAV?$CCountedPointer@VC3DClothPrimitive@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DClothPrimitive@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A96430, 115 bytes, __fastcall (first ecx, last edx), ret 0Ch. RELOCATION_MATCH. Self respell onto the shared headers (pick-any COMDAT, one explicit instantiation).
// Identity: spelt as its callers C3DPrimitive2::LoadBinary 0x00A92900 and vector<CCountedPointer<C3DClothPrimitive> >::resize 0x00A98540 bind it
//   (reloc_bindings); 4 / 4 shared COMDATs IDENTICAL to the 0x00A92900 object (0x00A98540 emits no copy).
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class C3DClothPrimitive;

template CCountedPointer<C3DClothPrimitive> * FABLE_FASTCALL std::__copy<CCountedPointer<C3DClothPrimitive> *, CCountedPointer<C3DClothPrimitive> *, int>(CCountedPointer<C3DClothPrimitive> *, CCountedPointer<C3DClothPrimitive> *, CCountedPointer<C3DClothPrimitive> *, std::random_access_iterator_tag const &, int *);
