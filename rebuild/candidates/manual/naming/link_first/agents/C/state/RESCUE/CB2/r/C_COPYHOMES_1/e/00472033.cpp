// public: __thiscall std::vector<enum EOpinionAttitudeType, class std::allocator<enum EOpinionAttitudeType>>::~vector<enum EOpinionAttitudeType, class std::allocator<enum EOpinionAttitudeType>>(void)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00472033.
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
// Leaf: ??1?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_BASE_DTOR_DECL_ONLY
enum EOpinionAttitudeType { };
#include "stlport/fable_containers.h"
#pragma optimize("s", on)
template std::vector<EOpinionAttitudeType>::~vector();
