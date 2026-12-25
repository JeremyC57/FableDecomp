// std::pair<float, std::list<C3DVector> >::`scalar deleting destructor'(unsigned int flags) -- release the point list, then free the pair when flags & 1
// Leaf: ??_G?$pair@MV?$list@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@std@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00850240, `ret 4`. The list sits at +4; its base destructor is 0x0048CA60.
// Identity: the value type of NCameraModes::CPhysicsCollisionPointsObject::SmartPointList (Ego_r.pdb layout: list<pair<float, list<C3DVector> > >); the
//   body stands directly before that list's clear() 0x00850280 and the class destructor 0x00850330. Nothing calls it.
// Shape: VC7.1 routes an explicit `p->~T()` through the scalar deleting destructor with flags 0.
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // 0x0048CA60
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
typedef std::pair<float, std::list<C3DVector> > TValue;
template void std::_Destroy<TValue>(TValue*);
