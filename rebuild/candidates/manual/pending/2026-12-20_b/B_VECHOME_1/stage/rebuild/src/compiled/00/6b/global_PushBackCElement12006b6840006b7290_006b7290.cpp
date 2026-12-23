// CArray<NEnvironmentInternal::CEnvironmentThemePriorityStack>::push_back(const CEnvironmentThemePriorityStack& x) -- copy x at the end, or grow through _M_insert_overflow
// Leaf: ?push_back@?$CArray@VCEnvironmentThemePriorityStack@NEnvironmentInternal@@@@QAEXABVCEnvironmentThemePriorityStack@NEnvironmentInternal@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B7290, 59 bytes, thiscall, `ret 4`.
// Identity: FableWin.pdb ?push_back@?$CArray@VCEnvironmentThemePriorityStack@NEnvironmentInternal@@@@QAEXABV... (environment.obj).
//   It grows through 0x006B7130, landed under this element's vector (CEnvironment::PriorityStackChannels, Ego_r.pdb).
// Callees: the element's copy constructor 0x006B6840, _M_insert_overflow 0x006B7130.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_PUSHBACK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACK_COPY_DECL
#include "engine/CEnvironmentThemePriorityStack.h"

template void CArray<NEnvironmentInternal::CEnvironmentThemePriorityStack>::push_back(const NEnvironmentInternal::CEnvironmentThemePriorityStack&);
