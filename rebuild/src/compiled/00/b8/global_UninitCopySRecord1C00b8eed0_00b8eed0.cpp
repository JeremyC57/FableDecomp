// std::__uninitialized_copy for CEngineOcclusionManager::COccluderFlareEntry -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAUCOccluderFlareEntry@CEngineOcclusionManager@@PAU12@@std@@YIPAUCOccluderFlareEntry@CEngineOcclusionManager@@PAU12@00ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B8EED0, length 74 bytes, `ret 8`: __fastcall (first ecx, last edx; result and the tag reference on the stack).
// Callers: vector<COccluderFlareEntry>::_M_insert_overflow 0x00B8F370 (0x00B8F3CB, 0x00B8F438) and _M_fill_insert 0x00B8F4E0 (0x00B8F581, 0x00B8F5E9).
// Callees: none. The element is copied member by member (seven dword moves), because C3DVector has a copy constructor of its own.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#define FABLE_RETAIL_CVERTEXSHADER
#include "stlport/fable_containers.h"
#include "engine/CEngineOcclusionManager.h"
template CEngineOcclusionManager::COccluderFlareEntry* __fastcall std::__uninitialized_copy(CEngineOcclusionManager::COccluderFlareEntry*, CEngineOcclusionManager::COccluderFlareEntry*, CEngineOcclusionManager::COccluderFlareEntry*, const std::__false_type&);
