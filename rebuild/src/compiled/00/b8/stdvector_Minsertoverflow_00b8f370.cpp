// std::vector<CEngineOcclusionManager::COccluderFlareEntry>::_M_insert_overflow -- STLport 4.6: grow to size + max(size, n), copy both halves and construct the new elements between them
// Leaf: ?_M_insert_overflow@?$vector@UCOccluderFlareEntry@CEngineOcclusionManager@@V?$allocator@UCOccluderFlareEntry@CEngineOcclusionManager@@@std@@@std@@IAEXPAUCOccluderFlareEntry@CEngineOcclusionManager@@ABU34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8F370, 243 bytes, thiscall, `ret 14h`.
// Identity (proven): its only caller is _M_fill_insert 0x00B8F4E0 (0x00B8F625) of the same vector, which resize 0x00B8F780 calls on CEngineOcclusionManager::FlareTests
//   (Ego_r.pdb CArray<COccluderFlareEntry>, 28-byte elements). The camera-tag element it had before belongs to the vector at 0x004D1360.
// Callees: malloc 0x00BFEA0E, __uninitialized_copy 0x00B8EED0 (twice), __uninitialized_fill_n 0x00B8E930, free 0x00BFEA14.
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#define FABLE_RETAIL_CVERTEXSHADER
#include "stlport/fable_containers.h"
#include "engine/CEngineOcclusionManager.h"
template void std::vector<CEngineOcclusionManager::COccluderFlareEntry>::_M_insert_overflow(CEngineOcclusionManager::COccluderFlareEntry*, const CEngineOcclusionManager::COccluderFlareEntry&, const std::__false_type&, unsigned int, bool);
