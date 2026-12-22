// std::fill(COccluderFlareEntry* first, COccluderFlareEntry* last, const COccluderFlareEntry& x) -- STLport 4.6 _algobase.h: assign x to every element of [first, last)
// Leaf: ??$fill@PAUCOccluderFlareEntry@CEngineOcclusionManager@@U12@@std@@YIXPAUCOccluderFlareEntry@CEngineOcclusionManager@@0ABU12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8E880, 40 bytes, /Gr TU, `ret 4`; 28-byte element.
// Identity: called only by std::vector<CEngineOcclusionManager::COccluderFlareEntry>::_M_fill_insert 0x00B8F4E0, which names it.
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_MEMBERS
#include "engine/CEngineOcclusionManager.h"
template void std::fill<CEngineOcclusionManager::COccluderFlareEntry*,CEngineOcclusionManager::COccluderFlareEntry>(CEngineOcclusionManager::COccluderFlareEntry*, CEngineOcclusionManager::COccluderFlareEntry*, const CEngineOcclusionManager::COccluderFlareEntry&);
