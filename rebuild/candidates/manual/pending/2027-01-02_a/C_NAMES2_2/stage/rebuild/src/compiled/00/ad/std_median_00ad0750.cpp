// std::__median<QuadricOptimiserInternals::COptimisedVertex::CGroup, bool (__fastcall*)(const CGroup&, const CGroup&)>(a, b, c, comp) -- STLport stl/_algo.c: the middle one of three by the function comp
// Leaf: ??$__median@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@P6I_NABV123@0@Z@std@@YIABVCGroup@COptimisedVertex@QuadricOptimiserInternals@@ABV123@00P6I_N00@Z@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD0750, 89 bytes, fastcall, `ret 8`; no caller and no stored address in Fable.exe.
// Name: descriptive (no PDB has STLport). The element from its place: lib_3d_quadric_optimiser_internals.obj, where the landed sort helpers 0x00AD08B0 to 0x00AD1DD0 behind it work on CGroup
//   with a comparator of this type (CGroup::CompareWeight 0x00AC6B40). It had a made-up element type before.
#define FABLE_RETAIL_STLP_INTROSORT_LOOP
#define FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP
#include "stlport/fable_containers.h"
#include "engine/QuadricOptimiserTypes.h"

typedef QuadricOptimiserInternals::COptimisedVertex::CGroup TGroup;
typedef bool (__fastcall* TGroupCompare)(const TGroup&, const TGroup&);
template const TGroup& __fastcall std::__median(const TGroup&, const TGroup&, const TGroup&, TGroupCompare);
