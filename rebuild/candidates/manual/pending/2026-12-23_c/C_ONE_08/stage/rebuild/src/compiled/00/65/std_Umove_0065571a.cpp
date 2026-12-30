// std::uninitialized_fill_n over C2DCoordI
// Leaf: ??$uninitialized_fill_n@PAVC2DCoordI@@IV1@@std@@YIPAVC2DCoordI@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065571A.
#pragma optimize("s", on)
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "engine/C2DCoordI.h"
#include "stlport/fable_containers.h"
template C2DCoordI* __fastcall std::uninitialized_fill_n<C2DCoordI*, unsigned int, C2DCoordI>(C2DCoordI*, unsigned int, const C2DCoordI&);
