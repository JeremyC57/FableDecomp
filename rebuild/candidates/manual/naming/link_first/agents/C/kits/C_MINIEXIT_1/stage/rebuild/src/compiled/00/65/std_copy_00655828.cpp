// std::__copy(pair<C3DVector, CCharString>* first, last, result, const random_access_iterator_tag&, int*) -- assigns the items from the first to the last, returns the end of the copy (STLport 4.6 _algobase.h, stlport/fable_containers.h)
// Leaf: ??$__copy@PAU?$pair@VC3DVector@@VCCharString@@@std@@PAU12@H@std@@YIPAU?$pair@VC3DVector@@VCCharString@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655828, 45 bytes, __fastcall, `ret 0Ch`, compiled for size; two calls, at 0x0065684D in erase 0x00656837 and at 0x00655E17 in 0x00655E0B. Callee: the pair's assignment 0x00654EB6.
// Name: no PDB lists it, because the PDB builds use another STL; STLport 4.6 source.
// The file also holds pair<C3DVector, CCharString>::operator= 0x00654EB6; its row is this source.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
typedef std::pair<C3DVector, CCharString> TPositionAndName;
#pragma optimize("s", on)

template TPositionAndName* __fastcall std::__copy(TPositionAndName*, TPositionAndName*, TPositionAndName*, const std::random_access_iterator_tag&, int*);
