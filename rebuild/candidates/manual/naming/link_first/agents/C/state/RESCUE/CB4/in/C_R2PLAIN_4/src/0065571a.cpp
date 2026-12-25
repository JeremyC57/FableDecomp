// Leaf: ??$uninitialized_fill_n@PAVC2DCoordI@@IV1@@std@@YIPAVC2DCoordI@@PAV1@IABV1@@Z
// Body: STLport 4.6 _uninitialized.h: __uninitialized_fill_n(first, n, x, __false_type()) (0x00612860), first and n stay in ecx / edx.
#pragma optimize("s", on)
#include "rebuild_abi.h"
class C2DCoordI;
#pragma optimize("y", off)              // frame pointer kept in this TU
#define FABLE_RETAIL_CHUNK_READER_PASS29
#define FABLE_RETAIL_STLP_UNINIT_FALSE_FASTCALL_DECL
#include "stlport/fable_containers.h"
template C2DCoordI* FABLE_FASTCALL std::uninitialized_fill_n(C2DCoordI*, unsigned int, const C2DCoordI&);
