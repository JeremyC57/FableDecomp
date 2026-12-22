// std::__uninitialized_fill_n for CEngineOcclusionManager::COccluderFlareEntry -- STLport 4.6: copy-construct n copies of x into raw storage at first and return the end
// Leaf: ??$__uninitialized_fill_n@PAUCOccluderFlareEntry@CEngineOcclusionManager@@IU12@@std@@YIPAUCOccluderFlareEntry@CEngineOcclusionManager@@PAU12@IABU12@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8E930, length 70 bytes, `ret 8`: __fastcall (first ecx, n edx; x and the tag reference on the stack).
// Callers: vector<COccluderFlareEntry>::_M_insert_overflow 0x00B8F370 (0x00B8F41C) and _M_fill_insert 0x00B8F4E0 (0x00B8F5C9), and the 18-byte wrapper
//   0x00B8EF40 (0x00B8EF4A), which no call, jump or address constant in the image refers to.
// Callees: none.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#define FABLE_RETAIL_CVERTEXSHADER
#include "stlport/fable_containers.h"
#include "engine/CEngineOcclusionManager.h"
template CEngineOcclusionManager::COccluderFlareEntry* __fastcall std::__uninitialized_fill_n(CEngineOcclusionManager::COccluderFlareEntry*, unsigned int, const CEngineOcclusionManager::COccluderFlareEntry&, const std::__false_type&);
