// std::_Vector_base<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~_Vector_base() -- free the block when there is one
// Leaf: ??1?$_Vector_base@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472038, 14 bytes, thiscall; size TU
// Identity: only the 5-byte jump 0x00472033 reaches it, and that jump is called only by the deleting destructor of COpinionDeedReactionDef 0x0047200D
//   at +0x3C = Ego_r.pdb COpinionDeedReactionDef::Attitudes, vector<EOpinionAttitudeType>. ~vector of a plain element is the jump, ~_Vector_base the
//   body: the landed pair 0x004DF54F / 0x004DF554.
#pragma optimize("s", on)
#include "stlport/fable_containers.h"
enum EOpinionAttitudeType;                                       // Ego_r.pdb enum (forward declaration, as engine/COpinionDeedReactionDef.h)
template std::_Vector_base<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~_Vector_base();
