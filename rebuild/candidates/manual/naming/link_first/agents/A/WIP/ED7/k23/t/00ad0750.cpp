#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"
typedef QuadricOptimiserInternals::COptimisedVertex::CGroup TGroup;
typedef bool (__fastcall* TGroupCompare)(const TGroup&, const TGroup&);
template const TGroup& __fastcall std::__median(const TGroup&, const TGroup&, const TGroup&, TGroupCompare);
