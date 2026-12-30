// STLport vector<vector<pair<C3DVector, C3DVector> > >::push_back (the trail points of CTCWeaponTrail).
// Leaf: ?push_back@?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@V?$allocator@V?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@std@@@2@@std@@QAEXABV?$vector@U?$pair@VC3DVector@@V1@@std@@V?$allocator@U?$pair@VC3DVector@@V1@@std@@@2@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770CD0, oracle length 59 bytes.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // 0x00770BB0
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY   // 0x0076FB00
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
namespace std {
template void vector<vector<pair<C3DVector, C3DVector> > >::push_back(const vector<pair<C3DVector, C3DVector> >&);
}
