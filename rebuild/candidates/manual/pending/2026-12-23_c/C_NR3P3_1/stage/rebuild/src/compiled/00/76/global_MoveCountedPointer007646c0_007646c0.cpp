// class CCountedPointer<class NShape::CShape> * __fastcall std::__copy<class CCountedPointer<class NShape::CShape> *, class CCountedPointer<class NShape::CShape> *, int>(class CCountedPointer<class NShape::CShape> *, class CCountedPointer<class NShape::CShape> *, class CCountedPointer<class NShape::CShape> *, struct std::random_access_iterator_tag const &, int *)
// Leaf: ??$__copy@PAV?$CCountedPointer@VCShape@NShape@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCShape@NShape@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007646C0.
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
namespace NShape {
class CShape;
}
template CCountedPointer<NShape::CShape> * __fastcall std::__copy<CCountedPointer<NShape::CShape> *, CCountedPointer<NShape::CShape> *, int>(CCountedPointer<NShape::CShape> *, CCountedPointer<NShape::CShape> *, CCountedPointer<NShape::CShape> *, std::random_access_iterator_tag const &, int *);
