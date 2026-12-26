// std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector() -- STLport vector destructor: destroying the plain elements is
//   empty, so the body is a tail jump into the base's out-of-line destructor (~_Vector_base 0x00472038)
// Leaf: ??1?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472033, 5 bytes: `jmp 0x00472038` (unit built for size).
// Name: Ego_d.pdb and FableWin.pdb 0x01A0F7A0. Its only caller is the deleting destructor of COpinionDeedReactionDef 0x0047200D, for the member
//   COpinionDeedReactionDef::Attitudes, vector<EOpinionAttitudeType>. The landed pair 0x004DF54F / 0x004DF554 has the same form.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY
#include "stlport/fable_containers.h"
enum EOpinionAttitudeType;                                       // as in the unit of 0x00472038

template std::vector<EOpinionAttitudeType, std::allocator<EOpinionAttitudeType> >::~vector();
