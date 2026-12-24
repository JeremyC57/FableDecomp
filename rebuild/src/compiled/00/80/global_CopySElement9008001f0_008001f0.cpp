// std::__copy(first, last, result, const random_access_iterator_tag&, int*) over pair<C2DVector, unsigned char>, 9 bytes.
// Leaf: ??$__copy@PAU?$pair@VC2DVector@@E@std@@PAU12@H@std@@YIPAU?$pair@VC2DVector@@E@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008001F0, 74 bytes, __fastcall, `ret 0Ch`, /O2. Callers 0x008008B0, 0x00800C60, 0x00A1D5D0.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#include "engine/C2DVector.h"
#include "stlport/fable_containers.h"
namespace std { template pair<C2DVector,unsigned char>* __fastcall __copy(pair<C2DVector,unsigned char>*,pair<C2DVector,unsigned char>*,pair<C2DVector,unsigned char>*,const random_access_iterator_tag&,int*); }
