// std::for_each<const pair<CCharString, C3DDummyObject>*, CPairToSingleFirst<vector<CCharString> > >(first, last, f) -- STLport 4.6 _algo.h
// Leaf: ??$for_each@PBU?$pair@VCCharString@@VC3DDummyObject@@@std@@V?$CPairToSingleFirst@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@@std@@YI?AV?$CPairToSingleFirst@V?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@@PBU?$pair@VCCharString@@VC3DDummyObject@@@0@0V1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A72F40, 96 bytes, `ret 8`.
// Identity: called by CPhysicsMesh::GetAllDummyObjectNames 0x00A6D090 over CPhysicsMesh::DummyObjects; the functor CPairToSingleFirst and its reference member are in Ego_r.pdb.
// The functor is push_back of the pair's first, expanded. Was a local record, functor and loop.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_CPAIR_TO_SINGLE_FIRST_PASS33
#define FABLE_RETAIL_STLP_FOR_EACH_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CVectorMap.h"
#include "engine/C3DDummyObject.h"
typedef std::pair<CCharString, C3DDummyObject> CDummyEntry;
typedef CPairToSingleFirst<std::vector<CCharString> > CCollectNames;
template CCollectNames __fastcall std::for_each(const CDummyEntry*, const CDummyEntry*, CCollectNames);
