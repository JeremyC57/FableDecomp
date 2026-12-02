// std::vector<QuadricOptimiserInternals::COptimisedBone>::_M_insert_overflow
// Leaf: ?_M_insert_overflow@?$vector@VCOptimisedBone@QuadricOptimiserInternals@@V?$allocator@VCOptimisedBone@QuadricOptimiserInternals@@@std@@@std@@IAEXPAVCOptimisedBone@QuadricOptimiserInternals@@ABV34@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#include "engine/COptimisedBone.h"
#include "stlport/fable_containers.h"

namespace std {
typedef QuadricOptimiserInternals::COptimisedBone Bone;
template void vector<Bone>::_M_insert_overflow(Bone*, const Bone&, const __false_type&, size_type, bool);
}
