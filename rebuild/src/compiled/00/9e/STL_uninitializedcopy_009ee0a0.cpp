// std::__uninitialized_copy for CGenericVar -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAVCGenericVar@@PAV1@@std@@YIPAVCGenericVar@@PAV1@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009EE0A0, 86 bytes (96 with padding), __fastcall (first in ecx, last in edx, result
//   and the tag reference on the stack, `ret 8`). Catalog label "_Copy_backward<CExplosionRing*,CExplosionRing*>" is
//   a propagated name: the vtable stored is 0x0129C3E4 = CGenericVar and the walk is forward.
// Callee: CCharString copy ctor 0x0099EC30.
// Layout: Ego_r.pdb CGenericVar (0x1C).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "engine/CGenericVar.h"
#include "stlport/fable_containers.h"
template CGenericVar* __fastcall std::__uninitialized_copy(CGenericVar*, CGenericVar*, CGenericVar*, const std::__false_type&);
